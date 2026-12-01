#include "pch.h"

#define CACHE_LINE (64)
#define MEM_PAGE_SIZE (4096)
#define EXPECTED_ARENA_SIZE (1024 * 1024)

#ifdef _DEBUG
void* MemoryHeader_Attach_Debug(void* ptr, DWORD size, const char* fileName, DWORD lineNum)
{
    MemoryHeader* header = (MemoryHeader*)ptr;
    header->_allocSize = size;
    header->_fileName = fileName;
    header->_lineNum = lineNum;
    return (void*)(++header);
}
#else
void* MemoryHeader_Attach_Release(void* ptr, DWORD size)
{
    MemoryHeader* header = (MemoryHeader*)ptr;
    header->_allocSize = size;

    return (void*)(++header);
}
#endif


MemoryHeader* MemoryHeader_Detach(void* ptr)
{
    return (MemoryHeader*)(ptr)-1;
}

MemoryChunk* MemoryChunk_Make(DWORD bucketSize, DWORD reserveCount)
{
    MemoryChunk* newChunk = (MemoryChunk*)malloc(sizeof(MemoryChunk));
    if (newChunk == NULL)
    {
        // TODO: 俊矾贸府
    }
    newChunk->_chunkSpinLock = 0;
    newChunk->_arenaSpinLock = 0;
    newChunk->_bucketCount = 0;
    newChunk->_allocCount = 0;
    newChunk->_bucketSize = bucketSize;
    newChunk->_arenaCount = 1;
    newChunk->_buckethead._next = NULL;

    DWORD arenaSize = MemoryPool_CalculateArenaSize(bucketSize);
    newChunk->_arenaSize = arenaSize;
    Arena* arena = (Arena*)malloc(sizeof(Arena));
    arena->_arena = (BYTE*)VirtualAlloc(NULL, arenaSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    arena->_arenaPos = 0;
    arena->_next = NULL;
    newChunk->_arenaHead._next = arena;

    return newChunk;
}

void MemoryChunk_Release(MemoryChunk* pool)
{
#ifdef _DEBUG
    Arena* arena = pool->_arenaHead._next;
    while (arena != NULL)
    {
        DWORD pos = 0;
        while (pos < pool->_arenaSize)
        {
            MemoryHeader* header = (MemoryHeader*)(arena->_arena + pos);
            if (header->_allocSize != 0)
            {
                wprintf(L"Memory Leak Detected!\n");
                wprintf(L"Bucket Size : %d", pool->_bucketSize);
                wprintf(L"%hs : %d", header->_fileName, header->_lineNum);
            }

            pos += pool->_bucketSize;
        }
        arena = arena->_next;
    }
#endif

    // TODO : Arena free 贸府
}


void MemoryChunk_Push(MemoryChunk* chunk, MemoryHeader* ptr)
{
    ptr->_allocSize = 0;

    AcquireSpinLock(&chunk->_chunkSpinLock);
    ptr->_next = (chunk->_buckethead)._next;
    (chunk->_buckethead)._next = ptr;
    ++chunk->_bucketCount;
    --chunk->_allocCount;
    ReleaseSpinLock(&chunk->_chunkSpinLock);
}

MemoryHeader* MemoryChunk_Pop(MemoryChunk* chunk)
{
    AcquireSpinLock(&chunk->_chunkSpinLock);
    MemoryHeader* header = chunk->_buckethead._next;
    if (header == NULL)
    {
        Arena* arena = chunk->_arenaHead._next;
        if (chunk->_arenaSize - arena->_arenaPos == 0)
        {
            Arena* newArena = (Arena*)malloc(sizeof(Arena));
            newArena->_arenaPos = 0;
            newArena->_arena = (BYTE*)VirtualAlloc(NULL, chunk->_arenaSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            newArena->_next = arena;
            chunk->_arenaHead._next = newArena;
            arena = newArena;
            ++chunk->_arenaCount;
        }
        header = (MemoryHeader*)(arena->_arena + arena->_arenaPos);
        arena->_arenaPos += chunk->_bucketSize;
        goto exit;
    }
    chunk->_buckethead._next = header->_next;
exit:
    --chunk->_bucketCount;
    ++chunk->_allocCount;
    ReleaseSpinLock(&chunk->_chunkSpinLock);
    return header;
}

DWORD MemoryChunk_CalculateArenaSize(DWORD bucketSize)
{
    DWORD a = bucketSize;
    DWORD b = MEM_PAGE_SIZE;

    while (b != 0)
    {
        DWORD temp = b;
        b = a % b;
        a = temp;
    }
    DWORD minArenaSize = (bucketSize * MEM_PAGE_SIZE) / a;
    DWORD result = ((EXPECTED_ARENA_SIZE) / minArenaSize) * minArenaSize;
    return result;
}
