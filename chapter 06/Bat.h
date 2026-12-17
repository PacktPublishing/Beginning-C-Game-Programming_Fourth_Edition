#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

// The player's bat: a simple white rectangle that slides left and right.
class Bat
{
private:
	Vector2f m_Position;

	// The rectangle we actually draw
	RectangleShape m_Shape;

	float m_Speed = 1000.0f;
	bool m_MovingRight = false;
	bool m_MovingLeft = false;

public:
	// Constructor - sets the bat's starting position
	Bat(float startX, float startY);

	FloatRect getPosition() const;
	RectangleShape getShape() const;

	void moveLeft();
	void moveRight();
	void stopLeft();
	void stopRight();

	void update(Time dt);
};
