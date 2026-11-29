#include "pch.h"

void (*OnConnect)(DWORD64, DWORD) = NULL;
void (*OnDisconnect)(DWORD64, DWORD) = NULL;
void (*OnRecv)(DWORD64, DWORD) = NULL;
void (*OnAccept)(DWORD64, DWORD) = NULL;