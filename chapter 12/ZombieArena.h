#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

// Build a tiled background into the vertex array rVA, covering 'arena'.
// Returns the tile size in pixels.
int createBackground(VertexArray& rVA, IntRect arena);
