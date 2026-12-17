// RectangleGraphics.cpp
#include "RectangleGraphics.h"
#include "GameObject.h"   // NOW we need the full GameObject - we read its position & size

RectangleGraphics::RectangleGraphics(sf::Color color)
{
	m_Shape.setFillColor(color);
}

void RectangleGraphics::update(GameObject& object, float dt)
{
	// Keep the visible box glued to the logical object.
	m_Shape.setPosition(object.position);
	m_Shape.setSize(object.size);
}

void RectangleGraphics::draw(sf::RenderTarget& target)
{
	target.draw(m_Shape);
}
