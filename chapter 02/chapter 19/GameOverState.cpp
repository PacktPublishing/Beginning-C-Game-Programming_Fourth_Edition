// GameOverState.cpp
#include "GameOverState.h"
#include "Game.h"
#include "PlayingState.h"
#include <memory>
#include <format>

using namespace sf;

GameOverState::GameOverState(Game& game, int score)
	: m_Game(game)
	, m_Message(game.font(), std::format("You fell!\nDistance: {}", score), 90)
	, m_Prompt(game.font(), "Press Enter to run again", 45)
{
	m_Message.setFillColor(Color::White);
	m_Message.setOrigin(m_Message.getLocalBounds().getCenter());
	m_Message.setPosition({ 640.f, 300.f });

	m_Prompt.setFillColor(Color(200, 200, 200));
	m_Prompt.setOrigin(m_Prompt.getLocalBounds().getCenter());
	m_Prompt.setPosition({ 640.f, 470.f });
}

void GameOverState::handleKeyPress(Keyboard::Key key)
{
	if (key == Keyboard::Key::Enter)
	{
		m_Game.sound().playClick();
		m_Game.changeState(std::make_unique<PlayingState>(m_Game));   // run again
	}
}

void GameOverState::draw()
{
	RenderWindow& w = m_Game.window();
	w.setView(w.getDefaultView());
	w.draw(m_Message);
	w.draw(m_Prompt);
}
