#pragma once

typedef struct MemoryHeader MemoryHeader;

typedef struct MemoryPool
{
	MemoryChunk* _memoryChunks[DEFAULT_MAX_BUCKETSIZE + 1];
} MemoryPool;

MemoryPool*		MemoryPool_Init(MemoryPool* pool);
void			MemoryPool_Release(MemoryPool* memoryManager);
MemoryHeader*	MemoryPool_Alloc(MemoryPool* memoryManager, DWORD size);
void			MemoryPool_Free(MemoryPool* memoryManager, MemoryHeader* ptr);

