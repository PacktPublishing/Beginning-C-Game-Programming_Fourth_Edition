// Game.h - owns the window, the shared assets, and the stack of states.
#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "GameState.h"
#include "TextureAtlas.h"
#include "SoundEngine.h"

// Game is the small, steady core everything hangs off. It owns the window and the
// assets (loaded once), holds the game's states, and runs the main loop -
// forwarding input, updates, and drawing to whichever state is active. States reach
// back through the accessors below to draw to the window or ask for a texture.
//
// EXTENDED VERSION: a state STACK instead of a single state.
//
// Chapter 19 held exactly one GameState at a time, and switching screens meant
// throwing the old one away. That is fine until you want to pause. A pause
// screen is not a replacement for the playing screen - it sits ON TOP of it,
// and when you dismiss it the game underneath must be exactly as you left it,
// mid-jump, fireballs frozen in mid-air.
//
// A stack gives you that for free: push the pause screen on top, pop it off
// again, and the playing state below never knew it happened. The same
// machinery would give you an options screen over the menu, or a "are you
// sure?" box over anything.
class Game
{
public:
	Game();

	void run();

	// Replace the entire stack with one new state (menu -> playing -> game over)
	void changeState(std::unique_ptr<GameState> newState);

	// Lay a new state on top, leaving the one below alive and untouched
	void pushState(std::unique_ptr<GameState> newState);

	// Take the top state off, revealing whatever was underneath
	void popState();

	sf::RenderWindow& window() { return m_Window; }
	const TextureAtlas& atlas() const { return m_Atlas; }
	const sf::Texture& backgroundTexture() const { return m_BackgroundTex; }
	const sf::Font& font() const { return m_Font; }
	SoundEngine& sound() { return m_Sound; }

private:
	void applyPendingAction();
	void drawStates();

	sf::RenderWindow m_Window;
	TextureAtlas m_Atlas;            // the sprite sheet + its named regions
	sf::Texture m_BackgroundTex;
	sf::Font m_Font;
	SoundEngine m_Sound;             // music + sound effects

	// The stack. The last element is the state on top - the one that gets
	// input and updates. Everything below it is asleep, but still alive.
	std::vector<std::unique_ptr<GameState>> m_States;

	// Changing the stack is DEFERRED, for the same reason Chapter 19 deferred
	// a state switch: a state usually asks for the change from inside its own
	// update(), and destroying it right then would delete an object part-way
	// through its own function. So we write down what was asked for, and do it
	// safely at the top of the next loop.
	enum class PendingAction { None, Change, Push, Pop };
	PendingAction m_PendingAction = PendingAction::None;
	std::unique_ptr<GameState> m_PendingState;
};
