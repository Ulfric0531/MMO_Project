#include "pch.h"

#define DEFAULT_POOL_COUNT 64

MemoryPool* MemoryPool_Init(MemoryPool* pool)
{
	DWORD bucketSize = 32;
	DWORD sameBucket = 1;
	for (; bucketSize < 512; bucketSize += 32)
	{
		MemoryChunk* chunk = MemoryChunk_Make(bucketSize, 0);
		for (; sameBucket <= bucketSize; ++sameBucket)
		{
			pool->_memoryChunks[sameBucket] = chunk;
		}
	}

	for (; bucketSize < 1024; bucketSize += 64)
	{
		MemoryChunk* chunk = MemoryChunk_Make(bucketSize, 0);
		for (; sameBucket <= bucketSize; ++sameBucket)
		{
			pool->_memoryChunks[sameBucket] = chunk;
		}
	}

	for (; bucketSize < 2048; bucketSize += 256)
	{
		MemoryChunk* chunk = MemoryChunk_Make(bucketSize, 0);
		for (; sameBucket <= bucketSize; ++sameBucket)
		{
			pool->_memoryChunks[sameBucket] = chunk;
		}
	}

	for (; bucketSize < DEFAULT_MAX_BUCKETSIZE; bucketSize += 1024)
	{
		MemoryChunk* chunk = MemoryChunk_Make(bucketSize, 0);
		for (; sameBucket <= bucketSize; ++sameBucket)
		{
			pool->_memoryChunks[sameBucket] = chunk;
		}
	}
	return pool;
}

void MemoryPool_Release(MemoryPool* memoryManager)
{
	// TODO
}

MemoryHeader* MemoryPool_Alloc(MemoryPool* memoryManager, DWORD size)
{
	return MemoryChunk_Pop(memoryManager->_memoryChunks[size + sizeof(MemoryHeader)]);
}

void MemoryPool_Free(MemoryPool* memoryManager, MemoryHeader* ptr)
{
	MemoryChunk_Push(memoryManager->_memoryChunks[ptr->_allocSize + sizeof(MemoryHeader)], ptr);
}
