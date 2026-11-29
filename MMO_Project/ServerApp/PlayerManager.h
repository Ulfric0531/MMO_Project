#pragma once
class Player;

class PlayerManager
{
public:
	PlayerManager(DWORD maxPlayerCount);
	~PlayerManager();

	void AddPlayer(DWORD64 peerId, DWORD peerIndex);
	void DeletePlayer(Player* player);
private:
	vector<Player*> _playerList;
	DWORD _currentPlayerCount;
	DWORD _maxPlayerCount;
	SRWLOCK _playerListLock;
};

