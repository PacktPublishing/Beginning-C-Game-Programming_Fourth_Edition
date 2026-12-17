// PauseState.h - a translucent overlay that freezes the game beneath it.
#pragma once
#include "GameState.h"
#include <SFML/Graphics.hpp>

class Game;

// The whole reason the state stack exists.
//
// Notice what this class does NOT have: any knowledge of the game it is
// pausing. It doesn't stop the player, freeze the fireballs, or remember where
// anything was. It doesn't need to - the playing state underneath simply stops
// being updated while this one is on top, and carries on untouched the moment
// this one is popped.
//
// It also has no update() of its own. There is nothing to update. A paused
// screen that does nothing at all is exactly right.
class PauseState : public GameState
{
public:
	explicit PauseState(Game& game);

	void handleKeyPress(sf::Keyboard::Key key) override;
	void draw() override;

	// Yes - draw the frozen game behind our translucent panel
	bool drawUnderneath() const override { return true; }

private:
	Game& m_Game;
	sf::RectangleShape m_Dimmer;
	sf::Text m_Message;
};
