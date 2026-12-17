#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

// A single spark of a firework.
//
// This is a struct, not a class. A struct is really just a class whose
// members are public by default - and that's exactly what we want here.
// A particle has no behavior to protect and no rules to enforce; it's a
// plain bundle of data that the main program moves around. When a type is
// pure data like this, a struct says so at a glance.
struct Particle
{
	Vector2f position;
	Vector2f velocity;
	Color color;

	float lifetime = 0.f;       // seconds of life remaining
	float totalLifetime = 1.f;  // starting lifetime, used to work out the fade
};
