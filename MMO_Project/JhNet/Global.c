#include "pch.h"

NetManager** g_NetManager = NULL;

LPFN_ACCEPTEX				JhNet_AcceptEx = NULL;
LPFN_CONNECTEX				JhNet_ConnectEx = NULL;
LPFN_DISCONNECTEX			JhNet_DisconnectEx = NULL;
LPFN_GETACCEPTEXSOCKADDRS	JhNet_GetAcceptExSockaddrs = NULL;