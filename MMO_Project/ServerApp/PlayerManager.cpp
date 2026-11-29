#include "pch.h"

PlayerManager::PlayerManager(DWORD maxPlayerCount)
	: _maxPlayerCount(maxPlayerCount)
	, _currentPlayerCount(0)
{
	InitializeSRWLock(&_playerListLock);
	_playerList.reserve(maxPlayerCount);
}

PlayerManager::~PlayerManager()
{
	for (DWORD i = 0; i < _maxPlayerCount; ++i)
	{
		if (_playerList[i] == nullptr)
		{
			continue;
		}
		delete _playerList[i];
	}
}

void PlayerManager::AddPlayer(DWORD64 peerId, DWORD peerIndex)
{
	AcquireSRWLockShared(&_playerListLock);
	for (DWORD i = 0; i < _maxPlayerCount; ++i)
	{
		if (_playerList[i] == nullptr)
		{
			Player* player = new Player(peerId, peerIndex, i);
			_playerList[i] = player;
			break;
		}
	}
	++_currentPlayerCount;
	ReleaseSRWLockShared(&_playerListLock);
}

void PlayerManager::DeletePlayer(Player* player)
{
	AcquireSRWLockShared(&_playerListLock);
	_playerList[player->_playerIndex] = nullptr;
	--_currentPlayerCount;
	ReleaseSRWLockShared(&_playerListLock);
	delete player;
}
