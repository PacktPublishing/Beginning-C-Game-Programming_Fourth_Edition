// Run! - Beginning C++ Game Programming, 4th Edition
// End of Chapter 19: the finished game. Everything now lives behind a small Game
// object that runs a State machine - menu, play, game-over. main() has almost
// nothing left to do, which is exactly how a well-structured program should look.

#include "Game.h"

int main()
{
	Game game;
	game.run();
	return 0;
}
