#include "Ball.h"
#include <cmath>   // for std::abs

Ball::Ball(float startX, float startY) : m_Position(startX, startY)
{
	m_Shape.setSize({ 25.f, 25.f });
	m_Shape.setPosition(m_Position);
}

FloatRect Ball::getPosition() const
{
	return m_Shape.getGlobalBounds();
}

RectangleShape Ball::getShape() const
{
	return m_Shape;
}

float Ball::getXVelocity() const
{
	return m_DirectionX;
}

// Bounce horizontally: flip the left/right direction
void Ball::reboundSides()
{
	m_DirectionX = -m_DirectionX;
}

// Bounce vertically: flip the up/down direction
void Ball::reboundBatOrTop()
{
	m_DirectionY = -m_DirectionY;
}

// The player missed - send the ball back to the top center, heading down
void Ball::reboundBottom()
{
	m_Position.y = 0.f;
	m_Position.x = 960.f;   // top center of a 1920-wide screen

	// Force the direction DOWNWARD. std::abs strips the minus sign off a
	// number, so whichever way the ball happened to be traveling, it now
	// heads down the screen - which is the only thing "reappear at the top"
	// can sensibly mean.
	m_DirectionY = std::abs(m_DirectionY);
}

void Ball::update(Time dt)
{
	// Move the ball, scaled by the time the last frame took
	m_Position.y += m_DirectionY * m_Speed * dt.asSeconds();
	m_Position.x += m_DirectionX * m_Speed * dt.asSeconds();

	m_Shape.setPosition(m_Position);
}
