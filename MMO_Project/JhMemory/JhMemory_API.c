#include "pch.h"
#define DLL_EXPORT
#include "JhMemory_API.h"

DLL_PROC void* JhMemory_Alloc(DWORD allocSize, LONG poolHandle)
{
    if (allocSize > DEFAULT_MAX_BUCKETSIZE - sizeof(MemoryHeader))
    {
        void* ptr = malloc(allocSize + sizeof(MemoryHeader));
        return MemoryHeader_Attach(ptr, allocSize);
    }
    MemoryHeader* ptr = MemoryPool_Alloc(NULL, allocSize);
    return MemoryHeader_Attach(ptr, allocSize);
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

DLL_PROC void JhMemory_StartService()
{
    return;
}

DLL_PROC void JhMemory_StopService()
{
    return;
}

DLL_PROC LONG JhMemory_MakeMemoryPool()
{
    return 0;
}
