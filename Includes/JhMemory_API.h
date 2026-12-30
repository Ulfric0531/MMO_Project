#ifdef JHMEMORY_EXPORTS
#define DLL_PROC __declspec(dllexport)
#else
#define DLL_PROC __declspec(dllimport)
#endif

#ifdef _DEBUG
#define JhMemory_Alloc(allocSize) \
JhMemory_Alloc_Debug(allocSize, __FILE__, __LINE__)
#else
#define JhMemory_Alloc(allocSize) \
JhMemory_Alloc_Release(allocSize)
#endif

DLL_PROC void*	JhMemory_Alloc_Debug(DWORD allocSize, const char* file, DWORD line);
DLL_PROC void*	JhMemory_Alloc_Release(DWORD allocSize);
DLL_PROC void	JhMemory_Free(void* ptr);
DLL_PROC BOOL	JhMemory_StartService();
DLL_PROC BOOL	JhMemory_StopService();
