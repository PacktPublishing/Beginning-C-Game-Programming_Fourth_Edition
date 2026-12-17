#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Zombie.h"

using namespace sf;

// Build a tiled background into the vertex array rVA, covering 'arena'.
// Returns the tile size in pixels.
int createBackground(VertexArray& rVA, IntRect arena);

// Create a horde of zombies spread around the edges of the arena.
std::vector<Zombie> createHorde(int numZombies, IntRect arena);
