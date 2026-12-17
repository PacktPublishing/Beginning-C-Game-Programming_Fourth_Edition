#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

#include "Random.h"
#include "Map.h"
#include "Player.h"
#include "Monster.h"

using namespace sf;

// The controller. It OWNS the world - a Random, a Map, the Player, and the
// monsters - and it runs one turn: move the player, resolve combat, then let
// the monsters reply. Keeping all of that here is what keeps main() tiny.
class Game
{
public:
    static constexpr int DEPTH_TO_WIN = 5;

    explicit Game(const Font& font);

    void movePlayer(int dx, int dy);   // one whole turn
    void reset();                      // fresh game
    void draw(RenderWindow& window);

    bool playerDead() const;
    bool escaped() const;
    int  playerHp() const;
    int  depth() const;

private:
    void buildLevel();                 // generate a fresh level into our members
    int  monsterIndexAt(int x, int y) const;
    void monsterTurn();

    Random m_random;
    Map    m_map;
    Player m_player;
    std::vector<Monster> m_monsters;
    int  m_depth = 1;
    bool m_escaped = false;

    // Rendering
    float m_cellW = 0.f;
    float m_cellH = 0.f;
    Text  m_rowText;
    Text  m_entity;
};
