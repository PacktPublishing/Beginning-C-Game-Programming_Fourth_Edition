// PauseState.cpp
#include "PauseState.h"
#include "Game.h"

using namespace sf;

PauseState::PauseState(Game& game)
	: m_Game(game)
	, m_Message(game.font(), "PAUSED\n\nPress P to carry on\nEsc to quit", 60)
{
	// A dark sheet over the whole window. The last number is alpha: 170 out of
	// 255, so the game stays visible but recedes.
	m_Dimmer.setSize({ 1280.f, 720.f });
	m_Dimmer.setFillColor(Color(0, 0, 0, 170));

	m_Message.setFillColor(Color::White);
	m_Message.setOrigin(m_Message.getLocalBounds().getCenter());
	m_Message.setPosition({ 640.f, 360.f });
}

void PauseState::handleKeyPress(Keyboard::Key key)
{
	if (key == Keyboard::Key::P)
	{
		m_Game.sound().playClick();

		// Take ourselves off the stack. The playing state underneath becomes
		// the top again and picks up precisely where it left off.
		m_Game.popState();
	}
}

void PauseState::draw()
{
	RenderWindow& w = m_Game.window();

	// Back to the fixed camera - the state below left the view following the
	// player, and our overlay wants screen coordinates, not world ones.
	w.setView(w.getDefaultView());
	w.draw(m_Dimmer);
	w.draw(m_Message);
}
