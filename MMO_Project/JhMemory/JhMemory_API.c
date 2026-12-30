#include "pch.h"
#define JHMEMORY_EXPORTS
#include "../..//Includes/JhMemory_API.h"

DLL_PROC void* JhMemory_Alloc_Debug(DWORD allocSize, const char* file, DWORD line)
{
    if (allocSize > DEFAULT_MAX_BUCKETSIZE - sizeof(MemoryHeader))
    {
        void* ptr = malloc(allocSize + sizeof(MemoryHeader));
        return MemoryHeader_Attach_Debug(ptr, allocSize, file, line);
    }
    MemoryHeader* ptr = MemoryPool_Alloc(NULL, allocSize);
    return MemoryHeader_Attach_Debug(ptr, allocSize, file, line);
}

DLL_PROC void* JhMemory_Alloc_Release(DWORD allocSize)
{
    if (allocSize > DEFAULT_MAX_BUCKETSIZE - sizeof(MemoryHeader))
    {
        void* ptr = malloc(allocSize + sizeof(MemoryHeader));
        return MemoryHeader_Attach_Release(ptr, allocSize);
    }
    MemoryHeader* ptr = MemoryPool_Alloc(NULL, allocSize);
    return MemoryHeader_Attach_Release(ptr, allocSize);
}

DLL_PROC void JhMemory_Free(void* ptr)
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
    if (g_MemoryPool != NULL)
    {
        return FALSE;
    }
    g_MemoryPool = (MemoryPool*)malloc(sizeof(MemoryPool));
    MemoryPool_Init(g_MemoryPool);
    return TRUE;
}

DLL_PROC BOOL JhMemory_StopService()
{
    if (g_MemoryPool == NULL)
    {
        return FALSE;
    }
    MemoryPool_Release(g_MemoryPool);
    g_MemoryPool = NULL;
    return TRUE;
}

