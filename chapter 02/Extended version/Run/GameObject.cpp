// GameObject.cpp
#include "GameObject.h"

void GameObject::addComponent(std::unique_ptr<Component> component)
{
	// std::move hands the pointer's ownership into the vector. After this line our
	// local 'component' is empty - the vector is the sole owner now.
	m_Components.push_back(std::move(component));
}

void GameObject::update(float dt)
{
	for (std::unique_ptr<Component>& c : m_Components)
	{
		// Here is polymorphism doing the work: we call update() on a Component*,
		// and C++ automatically runs the RIGHT version - the Physics one, the
		// PlayerControl one, whatever this particular component happens to be.
		c->update(*this, dt);
	}
}

void GameObject::draw(sf::RenderTarget& target)
{
	for (std::unique_ptr<Component>& c : m_Components)
	{
		c->draw(target);
	}
}

sf::FloatRect GameObject::getBounds() const
{
	return sf::FloatRect(position, size);
}
