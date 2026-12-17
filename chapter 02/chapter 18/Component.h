// Component.h - the abstract base class for everything a GameObject can DO or LOOK like.
#pragma once
#include <SFML/Graphics.hpp>

// A "forward declaration": we promise the compiler that a class called GameObject
// exists somewhere. That's all Component needs to know here - it only ever holds a
// *reference* to one, never a whole copy, so it doesn't need the full definition yet.
// (The real #include "GameObject.h" goes in the .cpp files that actually use it.)
class GameObject;

// You can never make a plain Component. It exists only to be inherited from:
// a RectangleGraphics IS a Component, a Physics IS a Component, and so on.
// Because every derived part shares this interface, a GameObject can hold a whole
// bag of different components and treat them all the same way. That is polymorphism.
class Component
{
public:
	// A virtual destructor. The golden rule: if a class has ANY virtual function,
	// give it a virtual destructor too. Without it, deleting a component through a
	// Component* would run the wrong destructor and quietly leak memory.
	virtual ~Component() = default;

	// Called once per frame to let the component update its slice of the object.
	// We give it an empty default body rather than making it "pure virtual", so a
	// component that only draws (and does no thinking) can simply ignore it.
	virtual void update(GameObject& object, float dt) {}

	// Called once per frame to let the component draw itself, if it draws anything.
	virtual void draw(sf::RenderTarget& target) {}
};
