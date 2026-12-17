#pragma once

#include <string>
#include <vector>

#include "Random.h"

// The dungeon's layout: a grid of tile characters.
//   '#' wall    '.' floor    '>' stairs down
// The Map owns the grid and knows how to generate it and answer questions about
// it. It knows nothing about how it is drawn - that is the Game's job.
class Map
{
public:
    static constexpr int WIDTH = 80;
    static constexpr int HEIGHT = 32;

    Map();   // starts as solid wall

    // Queries
    char at(int x, int y) const;
    const std::string& row(int y) const;
    bool inBounds(int x, int y) const;
    bool isWall(int x, int y) const;      // '#', or off the map
    bool isFloor(int x, int y) const;     // plain floor '.'
    bool isWalkable(int x, int y) const;  // floor '.' or stairs '>'
    void set(int x, int y, char tile);    // place a single tile (e.g. the stairs)

    // Generation
    void generateCave(Random& random);    // Chapter 10 - cellular automata
    void generateRooms(Random& random);   // Chapter 11 - rooms and corridors

    // Connectivity (Chapter 11 - recursion)
    std::vector<std::string> reachableFrom(int startX, int startY) const;

private:
    int  countWallNeighbors(int x, int y) const;
    void carveRoom(int rx, int ry, int rw, int rh);
    void carveCorridor(int x1, int y1, int x2, int y2);
    void floodFrom(int x, int y, std::vector<std::string>& seen) const;

    std::vector<std::string> m_tiles;
};
