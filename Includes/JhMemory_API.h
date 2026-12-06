#ifdef DLL_EXPORT 
#define DLL_PROC __declspec(dllexport)
#else
#define DLL_PROC __declspec(dllimport)
#endif

#ifdef _DEBUG
#define JhMemory_Alloc(allocSize, poolHandle, file, line); \
JhMemory_Alloc_Debug(allocSize, poolHandle, file, line);
#elif
#define JhMemoryAlloc(allocSize, poolHandle) \
JhMemory_Alloc_Release(allocSize, poolHandle);
#endif

DLL_PROC void*	JhMemory_Alloc_Debug(DWORD allocSize, LONG poolHandle, const char* file, DWORD line);
DLL_PROC void*	JhMemory_Alloc_Release(DWORD allocSize, LONG poolHandle);
DLL_PROC void	JhMemory_Free(void* ptr, LONG poolHandle);
DLL_PROC BOOL	JhMemory_StartService();
DLL_PROC void	JhMemory_StopService();
DLL_PROC LONG	JhMemory_MakeMemoryPool();
