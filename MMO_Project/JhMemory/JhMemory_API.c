#include "pch.h"
#define DLL_EXPORT
#include "../..//Includes/JhMemory_API.h"

DLL_PROC void* JhMemory_Alloc_Debug(DWORD allocSize, LONG poolHandle, const char* file, DWORD line)
{
    if (allocSize > DEFAULT_MAX_BUCKETSIZE - sizeof(MemoryHeader))
    {
        void* ptr = malloc(allocSize + sizeof(MemoryHeader));
        return MemoryHeader_Attach_Debug(ptr, allocSize, file, line);
    }
    MemoryHeader* ptr = MemoryPool_Alloc(NULL, allocSize);
    return MemoryHeader_Attach_Debug(ptr, allocSize, file, line);
}

DLL_PROC void* JhMemory_Alloc_Release(DWORD allocSize, LONG poolHandle)
{
    if (allocSize > DEFAULT_MAX_BUCKETSIZE - sizeof(MemoryHeader))
    {
        void* ptr = malloc(allocSize + sizeof(MemoryHeader));
        return MemoryHeader_Attach_Release(ptr, allocSize);
    }
    MemoryHeader* ptr = MemoryPool_Alloc(NULL, allocSize);
    return MemoryHeader_Attach_Release(ptr, allocSize);
}

DLL_PROC void JhMemory_Free(void* ptr, LONG poolHandle)
{
    MemoryHeader* freePtr = MemoryHeader_Detach(ptr);
    if (freePtr->_allocSize > DEFAULT_MAX_BUCKETSIZE - sizeof(MemoryHeader))
    {
        free(freePtr);
        return;
    }
    MemoryPool_Free(NULL, freePtr);
}

DLL_PROC BOOL JhMemory_StartService()
{
    if (g_MemoryManager != NULL)
    {
        return FALSE;
    }
    g_MemoryManager = MemoryManager_Make();
    return TRUE;
}

DLL_PROC void JhMemory_StopService()
{
    if (g_MemoryManager == NULL)
    {
        return FALSE;
    }
    MemoryManager_Release(g_MemoryManager);
    return TRUE;
}

DLL_PROC LONG JhMemory_MakeMemoryPool()
{
    if (g_MemoryManager == NULL)
    {
        return -1;
    }
    MemoryPool* newPool = MemoryPool_Make();
    LONG poolHandle = MemoryManager_AddPool(g_MemoryManager, newPool);
    return poolHandle;
}
