#ifdef DLL_EXPORT 
#define DLL_PROC __declspec(dllexport)
#else
#define DLL_PROC __declspec(dllimport)
#endif
#include <Windows.h>

typedef struct MemoryPool MemoryChunk;

DLL_PROC LONG JhNet_ServerServiceStart(DWORD maxPeerCount, DWORD iocpThreadCount);
DLL_PROC LONG JhNet_ClientServiceStart(DWORD maxPeerCount, DWORD iocpThreadCount);
DLL_PROC BOOL JhNet_Connect(LONG serviceHandle, WCHAR* serverIp, WORD serverPort);
DLL_PROC BOOL JhNet_Send(BYTE* buffer, DWORD size);


// Set Callback Function
DLL_PROC BOOL JhNet_SetOnConnect(void (*OnConnect)(DWORD64, DWORD));
DLL_PROC BOOL JhNet_SetOnDisconnect(void (*OnDisconnect)(DWORD64, DWORD));
DLL_PROC BOOL JhNet_SetOnAccept(void (*OnAccept)(DWORD64, DWORD));
DLL_PROC BOOL JhNet_SetOnRecv(void (*OnRecv)(DWORD64, DWORD));