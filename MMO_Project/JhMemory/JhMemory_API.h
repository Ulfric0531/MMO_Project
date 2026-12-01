#ifdef DLL_EXPORT 
#define DLL_PROC __declspec(dllexport)
#else
#define DLL_PROC __declspec(dllimport)
#endif

DLL_PROC void*	JhMemory_Alloc(DWORD allocSize, LONG poolHandle);
DLL_PROC void	JhMemory_Free(void* ptr, LONG poolHandle);
DLL_PROC void	JhMemory_StartService();
DLL_PROC void	JhMemory_StopService();
DLL_PROC LONG	JhMemory_MakeMemoryPool();
