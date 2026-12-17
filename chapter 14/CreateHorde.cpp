#include "ZombieArena.h"
#include <cstdlib>   // rand

// Build a horde and hand it back. Returning a std::vector by value looks like it
// would copy the whole horde, but C++ MOVES it out efficiently - no waste.
std::vector<Zombie> createHorde(int numZombies, IntRect arena)
{
	std::vector<Zombie> horde;
	horde.reserve(numZombies);   // we know how many, so grab the space up front

	int minX = arena.position.x + 20;
	int maxX = arena.position.x + arena.size.x - 20;
	int minY = arena.position.y + 20;
	int maxY = arena.position.y + arena.size.y - 20;

	for (int i = 0; i < numZombies; i++)
	{
		// Spawn each zombie somewhere around the four edges of the arena,
		// so they close in on the player who starts in the middle.
		int side = rand() % 4;
		float x = 0.f;
		float y = 0.f;
		switch (side)
		{
		case 0:  x = static_cast<float>(rand() % (maxX - minX) + minX); y = static_cast<float>(minY); break;
		case 1:  x = static_cast<float>(rand() % (maxX - minX) + minX); y = static_cast<float>(maxY); break;
		case 2:  x = static_cast<float>(minX); y = static_cast<float>(rand() % (maxY - minY) + minY); break;
		default: x = static_cast<float>(maxX); y = static_cast<float>(rand() % (maxY - minY) + minY); break;
		}

		int type = rand() % 3;   // bloater, chaser, or crawler
		horde.push_back(Zombie(type, Vector2f(x, y)));
	}

	return horde;
}
