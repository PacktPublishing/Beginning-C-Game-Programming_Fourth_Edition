// MenuState.h - the title screen.
#pragma once
#include "GameState.h"
#include <SFML/Graphics.hpp>

class Game;

class MenuState : public GameState
{
public:
	explicit MenuState(Game& game);

	void handleKeyPress(sf::Keyboard::Key key) override;
	void draw() override;

private:
	Game& m_Game;
	sf::Text m_Title;
	sf::Text m_Prompt;
};
