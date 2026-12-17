// RectangleGraphics.h - a component that draws its owner as a solid colored box.
#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>

// RectangleGraphics IS-A Component (that's what ": public Component" means). It
// keeps a rectangle shape, colors it, and each frame moves the shape to wherever
// its owner is before drawing it. We use plain boxes for now so the engine works
// end to end; we can swap in real sprites later without touching GameObject at all.
class RectangleGraphics : public Component
{
public:
	explicit RectangleGraphics(sf::Color color);

	// "override" tells the compiler we MEAN to replace Component's version. If we
	// ever misspell the name or get the parameters wrong, it becomes a friendly
	// compile error instead of a silent do-nothing bug.
	void update(GameObject& object, float dt) override;
	void draw(sf::RenderTarget& target) override;

private:
	sf::RectangleShape m_Shape;
};
