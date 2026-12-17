#include "Bullet.h"
#include <cmath>   // std::sqrt

Bullet::Bullet()
{
	// A small white square
	m_BulletShape.setSize({ 6.f, 6.f });
	m_BulletShape.setFillColor(Color::White);
}

void Bullet::shoot(float startX, float startY, float targetX, float targetY)
{
	m_InFlight = true;
	m_Position = { startX, startY };

	// The direction from the player to the target...
	float dx = targetX - startX;
	float dy = targetY - startY;

	// ...turned into a unit-length vector (length 1) by dividing by its length.
	float length = std::sqrt(dx * dx + dy * dy);
	if (length == 0.f) { length = 1.f; }   // guard against divide-by-zero
	m_DirectionX = dx / length;
	m_DirectionY = dy / length;

	m_Travelled = 0.f;
	m_BulletShape.setPosition(m_Position);
}

FloatRect Bullet::getPosition() const { return m_BulletShape.getGlobalBounds(); }
RectangleShape Bullet::getShape() const { return m_BulletShape; }
bool Bullet::isInFlight() const { return m_InFlight; }
void Bullet::stop() { m_InFlight = false; }

void Bullet::update(float elapsedTime)
{
	float step = m_BulletSpeed * elapsedTime;

	m_Position.x += m_DirectionX * step;
	m_Position.y += m_DirectionY * step;
	m_BulletShape.setPosition(m_Position);

	// Retire the bullet once it has flown its full range
	m_Travelled += step;
	if (m_Travelled > m_MaxRange)
	{
		m_InFlight = false;
	}
}
