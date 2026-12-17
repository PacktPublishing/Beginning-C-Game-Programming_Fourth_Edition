#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

// The player: a character that moves with WASD and aims with the mouse.
class Player
{
private:
	const float START_SPEED = 200.f;
	const float START_HEALTH = 100.f;

	// Where the player is in the world
	Vector2f m_Position;

	// The player no longer owns its texture - it borrows one from the shared
	// TextureHolder (see Chapter 13). The sprite is still handed that texture
	// when it is created.
	Sprite m_Sprite;

	// A little knowledge of the world the player lives in
	Vector2f m_Resolution;
	IntRect m_Arena;
	int m_TileSize = 0;

	// Which direction(s) is the player currently moving?
	bool m_UpPressed = false;
	bool m_DownPressed = false;
	bool m_LeftPressed = false;
	bool m_RightPressed = false;

	int m_Health = 0;
	int m_MaxHealth = 0;
	Time m_LastHit;      // when the player was last hit by a zombie
	float m_Speed = 0.f;

public:
	Player();

	// Get the player ready at the center of a fresh arena
	void spawn(IntRect arena, Vector2f resolution, int tileSize);

	// Take a hit from a zombie (returns true if health was actually lost)
	bool hit(Time timeHit);
	Time getLastHitTime() const;

	// Getters - hand information out to main() without exposing our data
	FloatRect getPosition() const;
	Vector2f getCenter() const;
	Angle getRotation() const;
	Sprite getSprite() const;
	int getHealth() const;

	// Record the player's movement intentions
	void moveLeft();
	void moveRight();
	void moveUp();
	void moveDown();
	void stopLeft();
	void stopRight();
	void stopUp();
	void stopDown();

	// Called once per frame to actually move and rotate the player
	void update(float elapsedTime, Vector2i mousePosition);
};
