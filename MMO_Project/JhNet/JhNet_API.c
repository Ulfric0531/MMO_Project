#include "pch.h"
#define DLL_EXPORT
#include "../../Includes/JhNet_API.h"

DLL_PROC BOOL JhNet_ServerServiceStart(DWORD maxPeerCount, DWORD iocpThreadCount)
{
	if (g_ServerService != NULL)
	{
		return FALSE;
	}
	g_ServerService = (JhNet*)malloc(sizeof(JhNet));
	return TRUE;
}

DLL_PROC BOOL JhNet_ClientServiceStart(DWORD maxPeerCount, DWORD iocpThreadCount)
{
	if (g_ClientService != NULL)
	{
		return FALSE;
	}
	g_ClientService = (JhNet*)malloc(sizeof(JhNet));
	return TRUE;
}

DLL_PROC BOOL JhNet_Send(BYTE* buffer, DWORD size)
{
	return TRUE;
}
