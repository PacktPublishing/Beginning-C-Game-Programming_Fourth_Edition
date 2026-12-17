#include "ZombieArena.h"
#include <cstdlib>   // rand

// Build a big tiled background out of one sprite sheet. The sheet stacks its
// tiles vertically: tile 0, 1, 2 are floor textures, and the tile at index
// TILE_TYPES is the wall. We use a wall tile around the border and a random
// floor tile everywhere else.
//
// Whatever we do to rVA we are really doing to the vertex array in main(),
// because rVA is a REFERENCE (the & in the signature).
int createBackground(VertexArray& rVA, IntRect arena)
{
	const int TILE_SIZE = 50;
	const int TILE_TYPES = 3;      // number of floor tiles in the sheet
	const int VERTS_PER_TILE = 6;  // two triangles make one square tile

	int worldWidth = arena.size.x / TILE_SIZE;
	int worldHeight = arena.size.y / TILE_SIZE;

	// SFML 3 has no "Quads" primitive, so each tile is two triangles.
	rVA.setPrimitiveType(PrimitiveType::Triangles);
	rVA.resize(worldWidth * worldHeight * VERTS_PER_TILE);

	int currentVertex = 0;

	for (int w = 0; w < worldWidth; w++)
	{
		for (int h = 0; h < worldHeight; h++)
		{
			// The four corners of this tile, in world pixels
			float x = static_cast<float>(w * TILE_SIZE);
			float y = static_cast<float>(h * TILE_SIZE);
			Vector2f topLeft(x, y);
			Vector2f topRight(x + TILE_SIZE, y);
			Vector2f bottomRight(x + TILE_SIZE, y + TILE_SIZE);
			Vector2f bottomLeft(x, y + TILE_SIZE);

			// Which tile from the sheet? Wall on the border, random floor inside.
			int tile;
			if (h == 0 || h == worldHeight - 1 || w == 0 || w == worldWidth - 1)
			{
				tile = TILE_TYPES;         // the wall is the last tile down the sheet
			}
			else
			{
				tile = rand() % TILE_TYPES;
			}

			// The matching four corners in the sprite sheet
			float ty = static_cast<float>(tile * TILE_SIZE);
			Vector2f tcTopLeft(0.f, ty);
			Vector2f tcTopRight(TILE_SIZE, ty);
			Vector2f tcBottomRight(TILE_SIZE, ty + TILE_SIZE);
			Vector2f tcBottomLeft(0.f, ty + TILE_SIZE);

			// Triangle 1: top-left, top-right, bottom-right
			rVA[currentVertex + 0].position = topLeft;
			rVA[currentVertex + 0].texCoords = tcTopLeft;
			rVA[currentVertex + 1].position = topRight;
			rVA[currentVertex + 1].texCoords = tcTopRight;
			rVA[currentVertex + 2].position = bottomRight;
			rVA[currentVertex + 2].texCoords = tcBottomRight;

			// Triangle 2: top-left, bottom-right, bottom-left
			rVA[currentVertex + 3].position = topLeft;
			rVA[currentVertex + 3].texCoords = tcTopLeft;
			rVA[currentVertex + 4].position = bottomRight;
			rVA[currentVertex + 4].texCoords = tcBottomRight;
			rVA[currentVertex + 5].position = bottomLeft;
			rVA[currentVertex + 5].texCoords = tcBottomLeft;

			currentVertex += VERTS_PER_TILE;
		}
	}

	return TILE_SIZE;
}
