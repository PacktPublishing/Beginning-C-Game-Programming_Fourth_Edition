// PhysicsComponent.cpp
#include "PhysicsComponent.h"
#include "GameObject.h"

namespace
{
	// Pixels per second, per second. Big, because game gravity is exaggerated to
	// feel snappy rather than realistic. Tune it to taste.
	constexpr float GRAVITY = 2000.f;
}

void PhysicsComponent::update(GameObject& object, float dt)
{
	object.velocity.y += GRAVITY * dt;         // gravity accelerates us downward
	object.position += object.velocity * dt;   // then we move by our velocity
}
