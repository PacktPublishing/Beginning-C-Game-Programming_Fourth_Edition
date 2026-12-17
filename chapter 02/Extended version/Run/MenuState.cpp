// MenuState.cpp
#include "MenuState.h"
#include "Game.h"
#include "PlayingState.h"
#include <memory>

using namespace sf;

MenuState::MenuState(Game& game)
	: m_Game(game)
	, m_Title(game.font(), "RUN!", 160)                          // SFML 3: Text needs a font now
	, m_Prompt(game.font(), "Press Enter to run\nEsc to quit", 45)
{
	m_Title.setFillColor(Color::White);
	m_Title.setOrigin(m_Title.getLocalBounds().getCenter());
	m_Title.setPosition({ 640.f, 260.f });

	m_Prompt.setFillColor(Color(200, 200, 200));
	m_Prompt.setOrigin(m_Prompt.getLocalBounds().getCenter());
	m_Prompt.setPosition({ 640.f, 470.f });
}

void MenuState::handleKeyPress(Keyboard::Key key)
{
	if (key == Keyboard::Key::Enter)
	{
		m_Game.sound().playClick();
		// Switch to a fresh game. This is the State pattern's whole point: one line.
		m_Game.changeState(std::make_unique<PlayingState>(m_Game));
	}
}

void MenuState::draw()
{
	RenderWindow& w = m_Game.window();
	w.setView(w.getDefaultView());
	w.draw(m_Title);
	w.draw(m_Prompt);
}
