// SpriteGraphics.h - draws its owner as a sprite, scaled to the object's size.
#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>

// Like RectangleGraphics, but it shows a slice of a real texture instead of a plain
// box. It borrows a texture (owned by the atlas, so it outlives us) and is handed
// the region of that texture to show. Each frame it scales the sprite to the
// object's size and moves it into place. It also exposes its sprite() so a partner
// component - the Animator - can switch WHICH region is shown, frame by frame.
class SpriteGraphics : public Component
{
public:
	SpriteGraphics(const sf::Texture& texture, sf::IntRect region);

	void update(GameObject& object, float dt) override;
	void draw(sf::RenderTarget& target) override;

	sf::Sprite& sprite() { return m_Sprite; }

private:
	sf::Sprite m_Sprite;
};
