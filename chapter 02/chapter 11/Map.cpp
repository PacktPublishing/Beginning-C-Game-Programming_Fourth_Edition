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

bool Map::isWalkable(int x, int y) const
{
    if (!inBounds(x, y))
    {
        return false;
    }
    char c = m_tiles[y][x];
    return c == '.' || c == '>';
}

void Map::set(int x, int y, char tile)
{
    if (inBounds(x, y))
    {
        m_tiles[y][x] = tile;
    }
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

void Map::carveRoom(int rx, int ry, int rw, int rh)
{
    for (int y = ry; y < ry + rh; y++)
    {
        for (int x = rx; x < rx + rw; x++)
        {
            m_tiles[y][x] = '.';
        }
    }
}

// Carve an L-shaped corridor from (x1, y1) to (x2, y2): along x, then along y.
void Map::carveCorridor(int x1, int y1, int x2, int y2)
{
    int x = x1;
    int y = y1;
    while (x != x2)
    {
        m_tiles[y][x] = '.';
        x += (x2 > x) ? 1 : -1;
    }
    while (y != y2)
    {
        m_tiles[y][x] = '.';
        y += (y2 > y) ? 1 : -1;
    }
    m_tiles[y][x] = '.';
}

void Map::generateRooms(Random& random)
{
    // Start solid, then carve rooms out of it
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            m_tiles[y][x] = '#';
        }
    }

    int numRooms = random.range(8, 14);
    int prevCX = 0;
    int prevCY = 0;
    for (int i = 0; i < numRooms; i++)
    {
        int w = random.range(5, 12);
        int h = random.range(4, 7);
        int x = random.range(1, WIDTH - w - 1);
        int y = random.range(1, HEIGHT - h - 1);

        carveRoom(x, y, w, h);

        int cx = x + w / 2;
        int cy = y + h / 2;

        // Connect each room to the previous one, so the whole dungeon links up
        if (i > 0)
        {
            carveCorridor(prevCX, prevCY, cx, cy);
        }
        prevCX = cx;
        prevCY = cy;
    }
}

std::vector<std::string> Map::reachableFrom(int startX, int startY) const
{
    std::vector<std::string> seen(HEIGHT, std::string(WIDTH, '0'));
    floodFrom(startX, startY, seen);
    return seen;
}

// Recursively mark every walkable tile reachable from (x, y). A classic use of
// recursion: the function calls itself on its four neighbors, spreading out
// until it hits walls, edges, or tiles it has already seen.
void Map::floodFrom(int x, int y, std::vector<std::string>& seen) const
{
    if (!inBounds(x, y))
    {
        return;                 // off the map
    }
    if (!isWalkable(x, y))
    {
        return;                 // a wall - can't flood through it
    }
    if (seen[y][x] == '1')
    {
        return;                 // already been here
    }

    seen[y][x] = '1';

    floodFrom(x + 1, y, seen);
    floodFrom(x - 1, y, seen);
    floodFrom(x, y + 1, seen);
    floodFrom(x, y - 1, seen);
}
