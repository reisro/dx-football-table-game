#include "YEGame.h"

YEGame::YEGame(const char* _game_name) : _game_name(_game_name)
{
}

YEGame::~YEGame()
{
	_game_name = nullptr;
}