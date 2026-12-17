#pragma once

#include <string>
#include <vector>

#include "Random.h"

// The dungeon's layout: a grid of tile characters.
//   '#' wall    '.' floor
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
    bool isFloor(int x, int y) const;     // floor '.'

    // Generation
    void generateCave(Random& random);    // cellular automata

private:
    int countWallNeighbors(int x, int y) const;

    std::vector<std::string> m_tiles;
};
