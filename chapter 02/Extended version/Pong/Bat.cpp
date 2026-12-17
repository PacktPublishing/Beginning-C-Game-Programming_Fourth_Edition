#include "Bat.h"

// The constructor runs when we create a Bat. The ": m_Position(...)" part
// is an initializer list - it sets m_Position before the body runs.
Bat::Bat(float startX, float startY) : m_Position(startX, startY)
{
	m_Shape.setSize({ 200.f, 20.f });
	m_Shape.setPosition(m_Position);
}

// Hand back the rectangle that wraps the bat, for collision testing.
// "const" promises this function won't change the bat.
FloatRect Bat::getPosition() const
{
	return m_Shape.getGlobalBounds();
}

// Hand back a copy of the shape so main() can draw it
RectangleShape Bat::getShape() const
{
	return m_Shape;
}

void Bat::moveLeft()  { m_MovingLeft = true; }
void Bat::moveRight() { m_MovingRight = true; }
void Bat::stopLeft()  { m_MovingLeft = false; }
void Bat::stopRight() { m_MovingRight = false; }

// Called once per frame - moves the bat based on the player's intentions
void Bat::update(Time dt)
{
	if (m_MovingLeft)
	{
		m_Position.x -= m_Speed * dt.asSeconds();
	}

	if (m_MovingRight)
	{
		m_Position.x += m_Speed * dt.asSeconds();
	}

	// Keep the bat on screen. The window is 1920 wide; getSize().x is the
	// bat's own width, so the furthest right the left edge can go is
	// 1920 minus the bat's width.
	if (m_Position.x < 0.f)
	{
		m_Position.x = 0.f;
	}
	else if (m_Position.x > 1920.f - m_Shape.getSize().x)
	{
		m_Position.x = 1920.f - m_Shape.getSize().x;
	}

	m_Shape.setPosition(m_Position);
}
