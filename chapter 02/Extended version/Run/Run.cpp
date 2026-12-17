// Run! - EXTENDED VERSION
// Beginning C++ Game Programming, 4th Edition
//
// This is the expanded Run! promised in Chapters 17 and 19. It is the finished
// Chapter 19 game plus:
//
//     * a minimap      - a third View, squeezed into a corner of the window
//     * a boost        - Left Shift gives a burst of speed, then a cooldown
//     * a knock-down   - a fireball costs one of three lives instead of
//                        ending the run on the spot
//     * a pause screen - press P; built on the state stack that Chapter 19
//                        describes but does not code
//
// Nothing in this file has changed. Everything still lives behind a small Game
// object, and main() has almost nothing left to do, which is exactly how a
// well-structured program should look. The additions are in PlayingState, Game
// and GameState, and in the new PauseState.
//
// ASSETS: none needed beyond what you already have. Drop these files into your
// Run project in place of the originals. Two of them are new, PauseState.h and
// PauseState.cpp, so Visual Studio does not know about them yet: right-click
// the project in Solution Explorer and choose Add > Existing Item to bring
// them in.

#include "Game.h"

int main()
{
	Game game;
	game.run();
	return 0;
}
