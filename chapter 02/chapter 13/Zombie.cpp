#include "Zombie.h"
#include "TextureHolder.h"
#include <cmath>   // std::atan2
#include <cstdlib>   // rand

// The three zombie types differ in speed and toughness.
constexpr float BLOATER_SPEED = 40.f;
constexpr float CHASER_SPEED = 80.f;
constexpr float CRAWLER_SPEED = 60.f;

constexpr float BLOATER_HEALTH = 5.f;
constexpr float CHASER_HEALTH = 1.f;
constexpr float CRAWLER_HEALTH = 3.f;

// Pick the texture for a type in the initializer list (so the sprite gets it now)
static const std::string& textureForType(int type)
{
	static const std::string bloater = "graphics/bloater.png";
	static const std::string chaser = "graphics/chaser.png";
	static const std::string crawler = "graphics/crawler.png";
	if (type == 0) { return bloater; }
	if (type == 1) { return chaser; }
	return crawler;
}

Zombie::Zombie(int type, Vector2f startPosition)
	: m_Type(type)
	, m_Position(startPosition)
	, m_Sprite(TextureHolder::GetTexture(textureForType(type)))
{
	// Set the speed and health for this type
	switch (type)
	{
	case 0:  m_Speed = BLOATER_SPEED; m_Health = BLOATER_HEALTH; break;
	case 1:  m_Speed = CHASER_SPEED;  m_Health = CHASER_HEALTH;  break;
	default: m_Speed = CRAWLER_SPEED; m_Health = CRAWLER_HEALTH; break;
	}

	// Give each zombie a little random speed variety so the horde spreads out
	m_Speed += static_cast<float>(rand() % 30);

	// Center the origin so the zombie rotates neatly
	m_Sprite.setOrigin(m_Sprite.getLocalBounds().getCenter());
	m_Sprite.setPosition(m_Position);
}

bool Zombie::hit()
{
	m_Health -= 1.f;
	if (m_Health <= 0.f)
	{
		m_Alive = false;
		// Move the corpse well off screen
		m_Sprite.setPosition({ -1000.f, -1000.f });
		return true;
	}
	return false;
}

bool Zombie::isAlive() const { return m_Alive; }
FloatRect Zombie::getPosition() const { return m_Sprite.getGlobalBounds(); }
Sprite Zombie::getSprite() const { return m_Sprite; }

void Zombie::update(float elapsedTime, Vector2f playerLocation)
{
	float step = m_Speed * elapsedTime;

	// Shuffle toward the player on each axis
	if (playerLocation.x > m_Position.x) { m_Position.x += step; }
	if (playerLocation.x < m_Position.x) { m_Position.x -= step; }
	if (playerLocation.y > m_Position.y) { m_Position.y += step; }
	if (playerLocation.y < m_Position.y) { m_Position.y -= step; }

	m_Sprite.setPosition(m_Position);

	// Face the player
	float angle = std::atan2(playerLocation.y - m_Position.y,
		playerLocation.x - m_Position.x) * 180.f / 3.14159265f;
	m_Sprite.setRotation(degrees(angle));
}
