#ifdef DLL_EXPORT 
#define DLL_PROC __declspec(dllexport)
#else
#define DLL_PROC __declspec(dllimport)
#endif

DLL_PROC void* JhAlloc(DWORD allocSize);
DLL_PROC void  JhFree(void* ptr);
