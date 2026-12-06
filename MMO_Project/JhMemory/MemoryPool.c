#include "pch.h"

#define DEFAULT_POOL_COUNT 64

MemoryPool* MemoryPool_Make()
{
	MemoryPool* memoryManager = (MemoryPool*)malloc(sizeof(MemoryPool));
	DWORD bucketSize = 32;
	DWORD sameBucket = 1;
	for (; bucketSize < 512; bucketSize += 32)
	{
		MemoryChunk* chunk = MemoryChunk_Make(bucketSize, 0);
		for (; sameBucket <= bucketSize; ++sameBucket)
		{
			memoryManager->_memoryChunks[sameBucket] = chunk;
		}
	}

	for (; bucketSize < 1024; bucketSize += 64)
	{
		MemoryChunk* chunk = MemoryChunk_Make(bucketSize, 0);
		for (; sameBucket <= bucketSize; ++sameBucket)
		{
			memoryManager->_memoryChunks[sameBucket] = chunk;
		}
	}

	for (; bucketSize < 2048; bucketSize += 256)
	{
		MemoryChunk* chunk = MemoryChunk_Make(bucketSize, 0);
		for (; sameBucket <= bucketSize; ++sameBucket)
		{
			memoryManager->_memoryChunks[sameBucket] = chunk;
		}
	}

	for (; bucketSize < DEFAULT_MAX_BUCKETSIZE; bucketSize += 1024)
	{
		MemoryChunk* chunk = MemoryChunk_Make(bucketSize, 0);
		for (; sameBucket <= bucketSize; ++sameBucket)
		{
			memoryManager->_memoryChunks[sameBucket] = chunk;
		}
	}
	return memoryManager;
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

MemoryManager* MemoryManager_Make()
{
	MemoryManager* manager = (MemoryManager*)malloc(sizeof(MemoryManager));
	manager->_currentPoolCount = 0;
	manager->_maxPoolCount = DEFAULT_POOL_COUNT;
	manager->_memoryPools = (MemoryPool**)malloc(sizeof(MemoryPool*) * DEFAULT_POOL_COUNT);
	InitializeSRWLock(&manager->_poolListLock);
	return manager;
}

void MemoryManager_Release(MemoryManager* memoryManager)
{
	for (DWORD i = 0; i < memoryManager->_currentPoolCount; ++i)
	{
		MemoryPool_Release(memoryManager->_memoryPools[i]);
	}
}

LONG MemoryManager_AddPool(MemoryManager* memoryManager, MemoryPool* pool)
{
	LONG handle = -1;

	AcquireSRWLockExclusive(&memoryManager->_poolListLock);
	if (memoryManager->_currentPoolCount == memoryManager->_maxPoolCount);
	{
		goto exit;
	}
	memoryManager->_memoryPools[memoryManager->_currentPoolCount] = pool;
	handle = memoryManager->_currentPoolCount;
	++memoryManager->_currentPoolCount;
exit:
	ReleaseSRWLockExclusive(&memoryManager->_poolListLock);
	return handle;
}
