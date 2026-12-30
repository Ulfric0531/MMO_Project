#include "pch.h"

void Peer_Init(Peer* out_Peer, SOCKET socket, SOCKADDR_IN remoteAddr, DWORD64 id, DWORD index)
{
	InitializeSRWLock(&out_Peer->_sendBufferLock);
	out_Peer->_socket = socket;
	memcpy(&out_Peer->_remoteAddr, &remoteAddr, sizeof(SOCKADDR_IN));
	out_Peer->_id = id;
	out_Peer->_index = index;
	RingBuffer_Init(&out_Peer->_recvBuffer, DEFAULT_RECVBUFF_SIZE);
	RingBuffer_Init(&out_Peer->_sendBuffer, DEFAULT_SENDBUFF_SIZE);
	OverlappedEx_Init(&out_Peer->_sendOverlap, IOTYPE_SEND, 0, NULL);
	OverlappedEx_Init(&out_Peer->_recvOverlap, IOTYPE_RECV, 0, NULL);
	OverlappedEx_Init(&out_Peer->_disconnectOverlap, IOTYPE_DISCONNECT, 0, NULL);
	out_Peer->_refCount = 1;  // for WSARecv
	out_Peer->_isConnected = 1;
	out_Peer->_onSend = 0;

	out_Peer->_emergencyBufferCount = 0;
	out_Peer->_emergencyBufferHead = NULL;
	out_Peer->_emergencyBufferTail = NULL;
	InitializeSRWLock(&out_Peer->_emergencyBufferLock);
}

void Peer_Release(Peer* peer)
{
	OverlappedEx_Release((OverlappedEx*)&peer->_sendOverlap);
	OverlappedEx_Release((OverlappedEx*)&peer->_recvOverlap);
	OverlappedEx_Release((OverlappedEx*)&peer->_disconnectOverlap);
	RingBuffer_Release(&peer->_recvBuffer);
	RingBuffer_Release(&peer->_sendBuffer);
	while (peer->_emergencyBufferHead == NULL)
	{
		EmergencyBuffer* next = peer->_emergencyBufferHead->_next;
		JhMemory_Free(peer->_emergencyBufferHead);
		peer->_emergencyBufferHead = next;
	}
	JhMemory_Free(peer);
}

void Peer_IncRefCount(Peer* peer)
{
	InterlockedIncrement(&peer->_refCount);
}

void Peer_DecRefCount(Peer* peer)
{
	if (InterlockedDecrement(&peer->_refCount) == 0)
	{
		// TODO : NetManager ReleaseSession
	}
}
