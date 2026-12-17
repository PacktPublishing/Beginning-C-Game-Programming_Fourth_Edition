// GameObject.h - a thing in the world, built out of components.
#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <string>
#include "Component.h"

// A GameObject is deliberately dumb. It knows WHERE it is, how BIG it is, and how
// fast it is moving - and it owns a list of Components that give it its behavior
// and its looks. It does NOT know whether it is the player, a platform, or anything
// else. We build a player by bolting player-ish components onto a bare GameObject.
// This is "composition over inheritance": prefer assembling objects from parts to
// growing a tall tower of subclasses.
class GameObject
{
public:
	sf::Vector2f position{ 0.f, 0.f };
	sf::Vector2f velocity{ 0.f, 0.f };
	sf::Vector2f size{ 50.f, 50.f };
	bool alive = true;         // when this goes false, the game deletes the object
	std::string tag;           // a label like "player" or "platform"

	// Hand a component over to this object. We take a unique_ptr *by value*, which
	// means "you are giving me sole ownership of this component" - the object now
	// owns it and will destroy it automatically when the object itself dies.
	void addComponent(std::unique_ptr<Component> component);

	// Run every component's update() / draw() for this frame.
	void update(float dt);
	void draw(sf::RenderTarget& target);

	// The object's rectangle in the world, handy for collision tests.
	sf::FloatRect getBounds() const;

	// Find the first component of a given type, or nullptr if we haven't got one.
	// dynamic_cast asks each component at run time "are you really a T?" and hands
	// back a T* if so. This is how one part of the game can reach into an object
	// and ask, say, "have you got a PlayerControl I can talk to?".
	template <typename T>
	T* getComponent()
	{
		for (std::unique_ptr<Component>& c : m_Components)
		{
			T* found = dynamic_cast<T*>(c.get());
			if (found != nullptr)
			{
				return found;
			}
		}
		return nullptr;
	}

private:
	// A vector of smart pointers. Each unique_ptr owns one component on the heap and
	// frees it for us. Because we store them as Component pointers, the vector can
	// hold every different kind of component side by side.
	std::vector<std::unique_ptr<Component>> m_Components;
};
