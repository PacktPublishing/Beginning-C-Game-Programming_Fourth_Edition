#include "Player.h"
#include "TextureHolder.h"
#include <cmath>   // std::atan2

// The sprite is handed a texture borrowed from the shared TextureHolder, so the
// player image is loaded once and reused - not copied into every Player.
Player::Player()
	: m_Sprite(TextureHolder::GetTexture("graphics/player.png"))
	, m_Health(static_cast<int>(START_HEALTH))
	, m_MaxHealth(static_cast<int>(START_HEALTH))
	, m_Speed(START_SPEED)
{
	// Origin at the center (player.png is 50x50) so the player spins in place
	m_Sprite.setOrigin({ 25.f, 25.f });
}

void Player::spawn(IntRect arena, Vector2f resolution, int tileSize)
{
	// Start in the middle of the arena, whatever size it is
	m_Position.x = arena.size.x / 2.f;
	m_Position.y = arena.size.y / 2.f;

	// Remember the arena and tile size so we can keep the player inside the walls
	m_Arena = arena;
	m_TileSize = tileSize;
	m_Resolution = resolution;

	// A fresh spawn means full health again
	m_Health = m_MaxHealth;
}

bool Player::hit(Time timeHit)
{
	// Only let a zombie hurt us at most five times a second
	if (timeHit.asMilliseconds() - m_LastHit.asMilliseconds() > 200)
	{
		m_LastHit = timeHit;
		m_Health -= 10;
		return true;
	}
	return false;
}

Time Player::getLastHitTime() const { return m_LastHit; }
FloatRect Player::getPosition() const { return m_Sprite.getGlobalBounds(); }
Vector2f Player::getCenter() const { return m_Position; }
Angle Player::getRotation() const { return m_Sprite.getRotation(); }
Sprite Player::getSprite() const { return m_Sprite; }
int Player::getHealth() const { return m_Health; }

void Player::moveLeft()  { m_LeftPressed = true; }
void Player::moveRight() { m_RightPressed = true; }
void Player::moveUp()    { m_UpPressed = true; }
void Player::moveDown()  { m_DownPressed = true; }
void Player::stopLeft()  { m_LeftPressed = false; }
void Player::stopRight() { m_RightPressed = false; }
void Player::stopUp()    { m_UpPressed = false; }
void Player::stopDown()  { m_DownPressed = false; }

void Player::update(float elapsedTime, Vector2i mousePosition)
{
	// Move according to which keys are held (speed x time, as ever)
	if (m_UpPressed)    { m_Position.y -= m_Speed * elapsedTime; }
	if (m_DownPressed)  { m_Position.y += m_Speed * elapsedTime; }
	if (m_RightPressed) { m_Position.x += m_Speed * elapsedTime; }
	if (m_LeftPressed)  { m_Position.x -= m_Speed * elapsedTime; }

	// Keep the player inside the arena's walls
	float left = static_cast<float>(m_Arena.position.x + m_TileSize);
	float right = static_cast<float>(m_Arena.position.x + m_Arena.size.x - m_TileSize);
	float top = static_cast<float>(m_Arena.position.y + m_TileSize);
	float bottom = static_cast<float>(m_Arena.position.y + m_Arena.size.y - m_TileSize);
	if (m_Position.x < left)   { m_Position.x = left; }
	if (m_Position.x > right)  { m_Position.x = right; }
	if (m_Position.y < top)    { m_Position.y = top; }
	if (m_Position.y > bottom) { m_Position.y = bottom; }

	m_Sprite.setPosition(m_Position);

	// Face the mouse. atan2 gives the angle (in radians) from the screen center
	// to the mouse; we convert to degrees for SFML.
	float angle = std::atan2(
		static_cast<float>(mousePosition.y) - m_Resolution.y / 2.f,
		static_cast<float>(mousePosition.x) - m_Resolution.x / 2.f)
		* 180.f / 3.14159265f;
	m_Sprite.setRotation(degrees(angle));
}
