// Game.h - owns the window, the shared assets, and the current state.
#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "GameState.h"
#include "TextureAtlas.h"
#include "SoundEngine.h"

// Game is the small, steady core everything hangs off. It owns the window and the
// assets (loaded once), holds the current GameState, and runs the main loop -
// forwarding input, updates, and drawing to whichever state is active. States reach
// back through the accessors below to draw to the window or ask for a texture.
class Game
{
public:
	Game();

	void run();
	void changeState(std::unique_ptr<GameState> newState);

	sf::RenderWindow& window() { return m_Window; }
	const TextureAtlas& atlas() const { return m_Atlas; }
	const sf::Texture& backgroundTexture() const { return m_BackgroundTex; }
	const sf::Font& font() const { return m_Font; }
	SoundEngine& sound() { return m_Sound; }

private:
	sf::RenderWindow m_Window;
	TextureAtlas m_Atlas;            // the sprite sheet + its named regions
	sf::Texture m_BackgroundTex;
	sf::Font m_Font;
	SoundEngine m_Sound;             // music + sound effects

	std::unique_ptr<GameState> m_State;          // the screen we're on now
	std::unique_ptr<GameState> m_PendingState;   // the screen we're about to switch to
};
