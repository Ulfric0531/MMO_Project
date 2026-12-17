#include "pch.h"
#define DLL_EXPORT
#include "../../Includes/JhNet_API.h"

DLL_PROC LONG JhNet_ServerServiceStart(DWORD maxPeerCount, DWORD iocpThreadCount)
{
	LONG JhNetHandle;
	return 0;
}

DLL_PROC LONG JhNet_ClientServiceStart(DWORD maxPeerCount, DWORD iocpThreadCount)
{
	LONG JhNetHandle;
	return 0;
}

DLL_PROC BOOL JhNet_Send(BYTE* buffer, DWORD size)
{
	return TRUE;
}
