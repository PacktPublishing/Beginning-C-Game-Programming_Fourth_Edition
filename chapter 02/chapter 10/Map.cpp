#include "Map.h"

Map::Map()
    : m_tiles(HEIGHT, std::string(WIDTH, '#'))
{
}

char Map::at(int x, int y) const
{
    return m_tiles[y][x];
}

const std::string& Map::row(int y) const
{
    return m_tiles[y];
}

bool Map::inBounds(int x, int y) const
{
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

bool Map::isWall(int x, int y) const
{
    if (!inBounds(x, y))
    {
        return true;   // off the map counts as wall
    }
    return m_tiles[y][x] == '#';
}

bool Map::isFloor(int x, int y) const
{
    return inBounds(x, y) && m_tiles[y][x] == '.';
}

int Map::countWallNeighbors(int x, int y) const
{
    int count = 0;
    for (int dy = -1; dy <= 1; dy++)
    {
        for (int dx = -1; dx <= 1; dx++)
        {
            if (dx == 0 && dy == 0)
            {
                continue;
            }
            if (isWall(x + dx, y + dy))
            {
                count++;   // off-map and '#' both count as wall
            }
        }
    }
    return count;
}

void Map::generateCave(Random& random)
{
    // Random fill: about 45% wall
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            m_tiles[y][x] = random.chance(45) ? '#' : '.';
        }
    }

    // Smooth five times, each pass judged from a fresh snapshot
    for (int step = 0; step < 5; step++)
    {
        std::vector<std::string> next = m_tiles;
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                next[y][x] = (countWallNeighbors(x, y) >= 5) ? '#' : '.';
            }
        }
        m_tiles = next;
    }
}
