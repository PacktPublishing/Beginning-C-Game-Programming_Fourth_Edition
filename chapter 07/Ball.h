#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

// The ball: a small square that bounces around the screen.
class Ball
{
private:
	Vector2f m_Position;
	RectangleShape m_Shape;

	float m_Speed = 500.0f;

	// Direction of travel on each axis (a positive or negative fraction)
	float m_DirectionX = 0.5f;
	float m_DirectionY = 0.5f;

public:
	Ball(float startX, float startY);

	FloatRect getPosition() const;
	RectangleShape getShape() const;
	float getXVelocity() const;

	void reboundSides();
	void reboundBatOrTop();
	void reboundBottom();

	void update(Time dt);
};
