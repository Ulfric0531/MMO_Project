#pragma once

extern JhNet* g_ServerService = NULL;
extern JhNet* g_ClientService = NULL;

extern LPFN_ACCEPTEX				JhNet_AcceptEx;
extern LPFN_CONNECTEX				JhNet_ConnectEx;
extern LPFN_DISCONNECTEX			JhNet_DisconnectEx;
extern LPFN_GETACCEPTEXSOCKADDRS	JhNet_GetAcceptExSockaddrs;

extern void (*OnConnect)(DWORD64, DWORD);
extern void (*OnDisconnect)(DWORD64, DWORD);
extern void (*OnRecv)(DWORD64, DWORD);
extern void (*OnAccept)(DWORD64, DWORD);