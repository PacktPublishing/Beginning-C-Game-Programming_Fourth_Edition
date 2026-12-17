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

// The player missed - send the ball back to the top center, heading down.
// Unchanged from the Chapter 7 version: we force the direction downward with
// std::abs rather than flipping it, because the ball is being repositioned
// rather than bounced.
void Ball::reboundBottom()
{
	m_Position.y = 0.f;
	m_Position.x = 960.f;   // top center of a 1920-wide screen
	m_DirectionY = std::abs(m_DirectionY);
}

// Bounce off the bat, steering by where along the bat we struck it.
//
// This is what turns Pong from a game of "be underneath it" into a game of
// aim: hit the ball with the edge of the bat and you can place your return.
void Ball::reboundBat(float hitOffset)
{
	// A glancing blow can report an offset slightly beyond the bat's end,
	// so clamp it - otherwise an edge hit could fling the ball near-flat.
	if (hitOffset < -1.f)
	{
		hitOffset = -1.f;
	}
	else if (hitOffset > 1.f)
	{
		hitOffset = 1.f;
	}

	// Steer sideways by where it struck...
	m_DirectionX = hitOffset * 0.75f;

	// ...and always send it back up the screen. Forcing the sign rather than
	// flipping it also cures the classic Pong bug where a ball that clips the
	// side of the bat gets stuck inside it, flipping back and forth.
	m_DirectionY = -std::abs(m_DirectionY);

	// Never let the ball travel too flat, or a rally could last all day
	if (std::abs(m_DirectionY) < 0.35f)
	{
		m_DirectionY = -0.35f;
	}

	// Every successful return makes the ball a little quicker. This one line
	// is what gives a long rally its rising tension - and the cap stops it
	// becoming so fast it tunnels straight through the bat between frames.
	m_Speed *= 1.1f;
	if (m_Speed > MAX_SPEED)
	{
		m_Speed = MAX_SPEED;
	}
}

void Ball::resetSpeed()
{
	m_Speed = START_SPEED;
}

void Ball::update(Time dt)
{
	// Move the ball, scaled by the time the last frame took
	m_Position.y += m_DirectionY * m_Speed * dt.asSeconds();
	m_Position.x += m_DirectionX * m_Speed * dt.asSeconds();

	m_Shape.setPosition(m_Position);
}
