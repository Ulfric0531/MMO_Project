#pragma once

#define DEFAULT_MAX_BUCKETSIZE 4096

typedef struct MemoryHeader
{
	DWORD _allocSize;
#ifdef _DEBUG
	DWORD		_lineNum;
	const char* _fileName;
#endif
	struct MemoryHeader* _next;

} MemoryHeader;

typedef struct Arena
{
	BYTE* _arena;
	struct Arena* _next;
	DWORD			_arenaPos;
} Arena;

typedef struct MemoryChunk
{
	volatile LONG _chunkSpinLock;
	volatile LONG _arenaSpinLock;

	DWORD _bucketCount;
	DWORD _allocCount;
	DWORD _bucketSize;
	DWORD _arenaCount;
	DWORD _arenaSize;

	struct MemoryHeader	_buckethead;
	Arena				_arenaHead;
} MemoryChunk;

void*			MemoryHeader_Attach_Debug(void* ptr, DWORD size, const char* fileName, DWORD lineNum);
void*			MemoryHeader_Attach_Release(void* ptr, DWORD size);
MemoryHeader*	MemoryHeader_Detach(void* ptr);

MemoryChunk*	MemoryChunk_Make(DWORD bucketSize, DWORD reserveCount);
void			MemoryChunk_Release(MemoryChunk* chunk);
void			MemoryChunk_Push(MemoryChunk* chunk, MemoryHeader* ptr);
MemoryHeader*	MemoryChunk_Pop(MemoryChunk* chunk);
DWORD			MemoryChunk_CalculateArenaSize(DWORD bucketSize);