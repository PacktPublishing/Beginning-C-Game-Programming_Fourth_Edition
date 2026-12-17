// GameState.h - the abstract base for every screen in the game.
#pragma once
#include <SFML/Window/Keyboard.hpp>

// The State pattern. Each screen of the game - the menu, the play field, the
// game-over screen - IS-A GameState, with its own way of handling input, updating,
// and drawing itself. The Game holds exactly one "current" state at a time and
// swaps it as the player moves between screens. Adding a new screen later (a
// controls page, a pause overlay) means writing one new class, nothing more.
//
// EXTENDED VERSION: the Game now keeps a *stack* of these rather than a single
// one, which is what makes a pause overlay possible - see Game.h. The only
// change needed here was the one extra virtual function below.
class GameState
{
public:
	virtual ~GameState() = default;

	virtual void handleKeyPress(sf::Keyboard::Key key) {}
	virtual void update(float dt) {}
	virtual void draw() {}

	// Should whatever is underneath this state still be drawn?
	//
	// A pause overlay says yes: it wants the frozen game visible behind its
	// translucent panel. A full screen like the menu says no, because it
	// covers everything anyway and drawing underneath would be wasted work.
	// Defaulting to false means every existing state keeps behaving exactly
	// as it did - only the new PauseState overrides this.
	virtual bool drawUnderneath() const { return false; }
};
