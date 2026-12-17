#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

// The ball: a small square that bounces around the screen.
//
// EXTENDED VERSION. Two changes from the Chapter 7 ball:
//   * it speeds up with every successful return, up to a cap
//   * it bounces off the bat at an angle that depends on WHERE it hits
class Ball
{
private:
	Vector2f m_Position;
	RectangleShape m_Shape;

	// The pace the ball starts at, and the fastest we will ever let it go.
	// Naming them like this beats scattering 500.f through the code: change
	// the feel of the whole game by editing one line.
	static constexpr float START_SPEED = 500.0f;
	static constexpr float MAX_SPEED = 1400.0f;

	float m_Speed = START_SPEED;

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

	// Bounce off the bat. hitOffset says where along the bat we struck:
	// -1 is the far left edge, 0 is dead center, +1 is the far right.
	void reboundBat(float hitOffset);

	// Put the ball back to its starting pace, ready for a new game
	void resetSpeed();

	void update(Time dt);
};
