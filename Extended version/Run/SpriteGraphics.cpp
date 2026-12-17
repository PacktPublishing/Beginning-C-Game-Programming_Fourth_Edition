// SpriteGraphics.cpp
#include "SpriteGraphics.h"
#include "GameObject.h"

SpriteGraphics::SpriteGraphics(const sf::Texture& texture, sf::IntRect region)
	: m_Sprite(texture)          // an SFML 3 Sprite must be handed a texture at birth
{
	m_Sprite.setTextureRect(region);   // ...then we point it at just our slice
}

void SpriteGraphics::update(GameObject& object, float dt)
{
	// Scale whatever region is currently showing so it fills the object's box.
	// getLocalBounds() reflects the current texture rect - which the Animator may be
	// changing every frame - so we always scale the *region*, never the whole sheet.
	sf::FloatRect bounds = m_Sprite.getLocalBounds();
	if (bounds.size.x > 0.f && bounds.size.y > 0.f)
	{
		m_Sprite.setScale({ object.size.x / bounds.size.x,
							object.size.y / bounds.size.y });
	}
	m_Sprite.setPosition(object.position);
}

void SpriteGraphics::draw(sf::RenderTarget& target)
{
	target.draw(m_Sprite);
}
