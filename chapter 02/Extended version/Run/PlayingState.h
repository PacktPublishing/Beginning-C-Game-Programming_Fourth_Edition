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

// EXTENDED VERSION. Three additions over Chapter 19:
//
//   * a MINIMAP, drawn with a third View, showing the platforms ahead
//   * a BOOST move on Left Shift - a burst of speed, then a cooldown
//   * fireballs that KNOCK YOU DOWN instead of killing you outright, costing
//     one of three lives and leaving you sprawled while the clock runs
//
// Together those turn a game you lose instantly into one you can recover from,
// which is what makes it worth replaying.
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
	void drawMiniMap();

	Game& m_Game;
	std::unique_ptr<GameObject> m_Player;
	std::vector<std::unique_ptr<GameObject>> m_Platforms;
	std::vector<std::unique_ptr<GameObject>> m_Fireballs;

	sf::View m_View;
	sf::Sprite m_Background;
	sf::Text m_Hud;

	// The third camera, and two shapes we reuse to draw everything on it
	sf::View m_MiniMap;
	sf::RectangleShape m_MiniMapBackdrop;
	sf::RectangleShape m_MiniMapBlip;

	InputDispatcher m_Input;
	std::mt19937 m_Rng;           // the Mersenne Twister from the Roguelike, back again

	float m_NextSpawnX = 0.f;     // where the next platform should begin
	float m_FireballTimer = 0.f;  // time since the last fireball
	float m_NextFireball = 2.f;   // when to launch the next one
	bool m_OnGround = false;
	int m_Score = 0;

	// --- New in the extended version ---
	int m_Lives = 3;
	float m_KnockdownTimer = 0.f;   // above zero: sprawled on the floor
	float m_InvulnTimer = 0.f;      // above zero: fireballs pass straight through
	float m_BoostTimer = 0.f;       // above zero: currently boosting
	float m_BoostCooldown = 0.f;    // above zero: not ready to boost again
	float m_FlashTimer = 0.f;       // drives the flicker while invulnerable
};
