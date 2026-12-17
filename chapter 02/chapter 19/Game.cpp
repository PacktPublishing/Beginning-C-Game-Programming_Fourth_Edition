// Game.cpp
#include "Game.h"
#include "MenuState.h"
#include <optional>

using namespace sf;

Game::Game()
	: m_Window(VideoMode({ 1280u, 720u }), "Run!")
	, m_BackgroundTex("graphics/backgroundTexture.png")
	, m_Font("fonts/KOMIKAP_.ttf")
{
	m_Window.setFramerateLimit(60);
	m_BackgroundTex.setRepeated(true);
	m_Atlas.load("graphics/texture.png", "graphics/atlas.txt");   // sheet + regions
	m_Sound.startMusic();                           // kick off the looping soundtrack
	m_State = std::make_unique<MenuState>(*this);   // we always start on the menu
}

void Game::changeState(std::unique_ptr<GameState> newState)
{
	// Deferred on purpose. A state often asks to switch from INSIDE its own update()
	// (the play state does exactly this when the player falls). Destroying that state
	// right now would delete the very object mid-way through its own function - a
	// crash. So we stash the new state and swap it in safely at the top of the loop.
	m_PendingState = std::move(newState);
}

void Game::run()
{
	Clock clock;
	while (m_Window.isOpen())
	{
		if (m_PendingState) { m_State = std::move(m_PendingState); }

		// Input: the window handles quitting; the current state handles the rest.
		while (const std::optional event = m_Window.pollEvent())
		{
			if (event->is<Event::Closed>()) { m_Window.close(); }
			if (const auto* key = event->getIf<Event::KeyPressed>())
			{
				if (key->code == Keyboard::Key::Escape) { m_Window.close(); }
				if (m_State) { m_State->handleKeyPress(key->code); }
			}
		}

		float dt = clock.restart().asSeconds();
		if (dt > 0.1f) { dt = 0.1f; }

		if (m_State) { m_State->update(dt); }

		m_Window.clear(Color(20, 20, 30));
		if (m_State) { m_State->draw(); }
		m_Window.display();
	}
}
