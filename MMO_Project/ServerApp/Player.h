#pragma once
class Player
{
	friend class PlayerManager;
public:
	Player(DWORD64 peerId, DWORD peerIndex, DWORD playerIndex);
	~Player();

private:
	DWORD64 _peerId;
	DWORD	_peerIndex;
	DWORD	_playerIndex;
};

