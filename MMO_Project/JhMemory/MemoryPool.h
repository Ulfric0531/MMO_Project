#pragma once

typedef struct MemoryHeader MemoryHeader;

typedef struct MemoryPool
{
	MemoryChunk* _memoryChunks[DEFAULT_MAX_BUCKETSIZE + 1];
} MemoryPool;

typedef struct MemoryManager
{
	MemoryPool**	_memoryPools;
	DWORD			_currentPoolCount;
	DWORD			_maxPoolCount;
	SRWLOCK			_poolListLock;
} MemoryManager;

MemoryPool*		MemoryPool_Make();
void			MemoryPool_Release(MemoryPool* memoryManager);
MemoryHeader*	MemoryPool_Alloc(MemoryPool* memoryManager, DWORD size);
void			MemoryPool_Free(MemoryPool* memoryManager, MemoryHeader* ptr);

MemoryManager*	MemoryManager_Make();
void			MemoryManager_Release(MemoryManager* memoryManager);
LONG			MemoryManager_AddPool(MemoryManager* memoryManager, MemoryPool* pool);
