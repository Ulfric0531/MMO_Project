#include "pch.h"

Player::Player(DWORD64 peerId, DWORD peerIndex, DWORD playerIndex)
	: _peerId(peerId)
	, _peerIndex(peerIndex)
	, _playerIndex(playerIndex)
{
}

Player::~Player()
{
}
