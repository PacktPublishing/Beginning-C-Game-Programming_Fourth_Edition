// GameOverState.h - the "you fell" screen.
#pragma once
#include "GameState.h"
#include <SFML/Graphics.hpp>

class Game;

class GameOverState : public GameState
{
public:
	GameOverState(Game& game, int score);

	void handleKeyPress(sf::Keyboard::Key key) override;
	void draw() override;

private:
	Game& m_Game;
	sf::Text m_Message;
	sf::Text m_Prompt;
};
