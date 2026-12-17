// PhysicsComponent.h - gives its owner gravity and movement.
#pragma once
#include "Component.h"

// Any object with a PhysicsComponent falls under gravity and moves by its velocity.
// Bolt it onto the player; leave it off the platforms, and they stay put. That is
// composition at work: an object's behavior is decided by which components it wears.
class PhysicsComponent : public Component
{
public:
	void update(GameObject& object, float dt) override;
};
