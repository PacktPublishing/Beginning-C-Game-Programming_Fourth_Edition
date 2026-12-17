#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

// A single bullet. Fired from the player toward the crosshair, it flies in a
// straight line until it travels too far or hits a zombie.
class Bullet
{
private:
	Vector2f m_Position;
	RectangleShape m_BulletShape;   // a small rectangle - no texture needed

	bool m_InFlight = false;
	float m_BulletSpeed = 1000.f;

	// A unit-length direction of travel, set when the bullet is fired
	float m_DirectionX = 0.f;
	float m_DirectionY = 0.f;

	float m_Travelled = 0.f;
	// Not 'const': a const member would stop std::erase_if from shuffling
	// bullets around in the vector when it clears out the spent ones.
	float m_MaxRange = 1200.f;

public:
	Bullet();

	// Send the bullet flying from (startX, startY) toward (targetX, targetY)
	void shoot(float startX, float startY, float targetX, float targetY);

	FloatRect getPosition() const;
	RectangleShape getShape() const;
	bool isInFlight() const;
	void stop();

	void update(float elapsedTime);
};
