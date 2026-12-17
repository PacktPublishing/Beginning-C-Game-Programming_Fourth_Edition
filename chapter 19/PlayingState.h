// PlayingState.h - the game itself: running, jumping, endless platforms.
#pragma once
#include "GameState.h"
#include "GameObject.h"
#include "InputDispatcher.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <random>

class Game;

class PlayingState : public GameState
{
public:
	explicit PlayingState(Game& game);

	void handleKeyPress(sf::Keyboard::Key key) override;
	void update(float dt) override;
	void draw() override;

private:
	void spawnPlatformsAhead();   // top up the world in front of the player
	void updateFireballs(float dt);

	Game& m_Game;
	std::unique_ptr<GameObject> m_Player;
	std::vector<std::unique_ptr<GameObject>> m_Platforms;
	std::vector<std::unique_ptr<GameObject>> m_Fireballs;

	sf::View m_View;
	sf::Sprite m_Background;
	sf::Text m_Hud;

	InputDispatcher m_Input;
	std::mt19937 m_Rng;           // the Mersenne Twister from the Roguelike, back again

	float m_NextSpawnX = 0.f;     // where the next platform should begin
	float m_FireballTimer = 0.f;  // time since the last fireball
	float m_NextFireball = 2.f;   // when to launch the next one
	bool m_OnGround = false;
	int m_Score = 0;
};
