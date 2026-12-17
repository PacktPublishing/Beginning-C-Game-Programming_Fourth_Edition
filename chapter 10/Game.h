#pragma once

#include <SFML/Graphics.hpp>

#include "Random.h"
#include "Map.h"
#include "Player.h"

using namespace sf;

// The controller. It OWNS the world - a Random, a Map, and the Player - and ties
// them together: generate a cave, move the player, draw everything. Keeping all
// of that here is what keeps main() tiny.
class Game
{
public:
    explicit Game(const Font& font);

    void movePlayer(int dx, int dy);   // step, if the target is floor
    void newLevel();                   // R: carve a fresh cave
    void draw(RenderWindow& window);

private:
    Random m_random;
    Map    m_map;
    Player m_player;

    // Rendering
    float m_cellW = 0.f;
    float m_cellH = 0.f;
    Text  m_rowText;
    Text  m_entity;
};
