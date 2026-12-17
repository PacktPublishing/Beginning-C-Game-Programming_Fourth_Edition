#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

// A single zombie. There are three types (bloater, chaser, crawler) that differ
// in speed, health, and appearance.
class Zombie
{
private:
	int m_Type;          // 0 = bloater, 1 = chaser, 2 = crawler
	Vector2f m_Position;
	Sprite m_Sprite;
	float m_Speed = 0.f;
	float m_Health = 0.f;
	bool m_Alive = true;

public:
	// The type is chosen at creation so the sprite can get the right texture now
	Zombie(int type, Vector2f startPosition);

	// Take a bullet. Returns true if this hit kills the zombie.
	bool hit();
	bool isAlive() const;

	FloatRect getPosition() const;
	Sprite getSprite() const;

	// Chase the player, once per frame
	void update(float elapsedTime, Vector2f playerLocation);
};
