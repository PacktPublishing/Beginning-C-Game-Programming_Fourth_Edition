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
	m_States.push_back(std::make_unique<MenuState>(*this));   // we always start on the menu
}

void Game::changeState(std::unique_ptr<GameState> newState)
{
	m_PendingState = std::move(newState);
	m_PendingAction = PendingAction::Change;
}

void Game::pushState(std::unique_ptr<GameState> newState)
{
	m_PendingState = std::move(newState);
	m_PendingAction = PendingAction::Push;
}

void Game::popState()
{
	m_PendingAction = PendingAction::Pop;
}

void Game::applyPendingAction()
{
	switch (m_PendingAction)
	{
	case PendingAction::Change:
		// A wholesale change: everything currently on the stack goes
		m_States.clear();
		m_States.push_back(std::move(m_PendingState));
		break;

	case PendingAction::Push:
		m_States.push_back(std::move(m_PendingState));
		break;

	case PendingAction::Pop:
		// Guard the empty case. Popping the last state would leave the loop
		// with nothing to run, and back() on an empty vector is undefined
		// behavior - the kind of bug that only shows up in front of an audience.
		if (!m_States.empty())
		{
			m_States.pop_back();
		}
		break;

	case PendingAction::None:
		break;
	}

	m_PendingAction = PendingAction::None;
}

void Game::drawStates()
{
	if (m_States.empty())
	{
		return;
	}

	// Work downwards from the top to find the lowest state that has to be
	// drawn, then draw upwards from there - so the pause panel lands on top
	// of the game, not underneath it.
	std::size_t first = m_States.size() - 1;
	while (first > 0 && m_States[first]->drawUnderneath())
	{
		first--;
	}

	for (std::size_t i = first; i < m_States.size(); i++)
	{
		m_States[i]->draw();
	}
}

void Game::run()
{
	Clock clock;
	while (m_Window.isOpen())
	{
		applyPendingAction();

		if (m_States.empty())
		{
			m_Window.close();
			break;
		}

		// Only the state on top gets input and updates. That single fact is
		// what makes pausing work: the playing state below simply stops being
		// asked to update, so it stands perfectly still until it is on top again.
		GameState& top = *m_States.back();

		// Input: the window handles quitting; the current state handles the rest.
		while (const std::optional event = m_Window.pollEvent())
		{
			if (event->is<Event::Closed>()) { m_Window.close(); }
			if (const auto* key = event->getIf<Event::KeyPressed>())
			{
				if (key->code == Keyboard::Key::Escape) { m_Window.close(); }
				top.handleKeyPress(key->code);
			}
		}

		float dt = clock.restart().asSeconds();
		if (dt > 0.1f) { dt = 0.1f; }

		top.update(dt);

		m_Window.clear(Color(20, 20, 30));
		drawStates();
		m_Window.display();
	}
}
