// GameState.h - the abstract base for every screen in the game.
#pragma once
#include <SFML/Window/Keyboard.hpp>

// The State pattern. Each screen of the game - the menu, the play field, the
// game-over screen - IS-A GameState, with its own way of handling input, updating,
// and drawing itself. The Game holds exactly one "current" state at a time and
// swaps it as the player moves between screens. Adding a new screen later (a
// controls page, a pause overlay) means writing one new class, nothing more.
class GameState
{
public:
	virtual ~GameState() = default;

	virtual void handleKeyPress(sf::Keyboard::Key key) {}
	virtual void update(float dt) {}
	virtual void draw() {}
};
