#include "Game.h"

#include <cstdlib>   // std::abs

namespace
{
    constexpr unsigned int CHAR_SIZE = 24;
    constexpr float MAP_X = 40.f;
    constexpr float MAP_Y = 60.f;
}

Game::Game(const Font& font)
    : m_rowText(font, "", CHAR_SIZE)
    , m_entity(font, "", CHAR_SIZE)
{
    // Measure one monospace cell so the ASCII grid lines up perfectly.
    Text ruler(font, "WW", CHAR_SIZE);
    m_cellW = ruler.findCharacterPos(1).x - ruler.findCharacterPos(0).x;
    m_cellH = font.getLineSpacing(CHAR_SIZE);

    m_rowText.setFillColor(Color(140, 140, 150));

    buildLevel();
}

void Game::buildLevel()
{
    std::vector<std::string> reachable;
    int reachableCount = 0;

    // Keep generating until the player's connected area is big enough to play in.
    do
    {
        if (m_random.chance(50))
        {
            m_map.generateCave(m_random);
        }
        else
        {
            m_map.generateRooms(m_random);
        }

        do
        {
            m_player.placeAt(m_random.range(1, Map::WIDTH - 2),
                             m_random.range(1, Map::HEIGHT - 2));
        } while (!m_map.isFloor(m_player.x(), m_player.y()));

        reachable = m_map.reachableFrom(m_player.x(), m_player.y());
        reachableCount = 0;
        for (int y = 0; y < Map::HEIGHT; y++)
        {
            for (int x = 0; x < Map::WIDTH; x++)
            {
                if (reachable[y][x] == '1')
                {
                    reachableCount++;
                }
            }
        }
    } while (reachableCount < 100);

    // Stairs: the reachable tile furthest from the player (always exists).
    int bestDist = -1;
    int sx = m_player.x();
    int sy = m_player.y();
    for (int y = 0; y < Map::HEIGHT; y++)
    {
        for (int x = 0; x < Map::WIDTH; x++)
        {
            if (reachable[y][x] == '1')
            {
                int d = std::abs(x - m_player.x()) + std::abs(y - m_player.y());
                if (d > bestDist)
                {
                    bestDist = d;
                    sx = x;
                    sy = y;
                }
            }
        }
    }
    m_map.set(sx, sy, '>');

    // Monsters: on reachable tiles, not too close to the player, not stacked.
    m_monsters.clear();
    int numMonsters = 3 + m_depth * 2;
    int placed = 0;
    int attempts = 0;
    while (placed < numMonsters && attempts < 1000)
    {
        attempts++;
        int mx = m_random.range(1, Map::WIDTH - 2);
        int my = m_random.range(1, Map::HEIGHT - 2);
        if (reachable[my][mx] != '1') { continue; }
        if (mx == sx && my == sy) { continue; }
        if (std::abs(mx - m_player.x()) + std::abs(my - m_player.y()) < 6) { continue; }
        if (monsterIndexAt(mx, my) != -1) { continue; }
        m_monsters.push_back(Monster(mx, my, m_random.range(2, 4)));
        placed++;
    }
}

int Game::monsterIndexAt(int x, int y) const
{
    for (std::size_t i = 0; i < m_monsters.size(); i++)
    {
        if (m_monsters[i].x() == x && m_monsters[i].y() == y)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void Game::movePlayer(int dx, int dy)
{
    int nx = m_player.x() + dx;
    int ny = m_player.y() + dy;
    if (!m_map.inBounds(nx, ny))
    {
        return;
    }

    int mi = monsterIndexAt(nx, ny);
    if (mi >= 0)
    {
        // Attack the monster we bumped into.
        m_monsters[mi].takeDamage(2);
        if (!m_monsters[mi].isAlive())
        {
            m_monsters.erase(m_monsters.begin() + mi);
        }
        monsterTurn();
    }
    else if (m_map.at(nx, ny) == '>')
    {
        // The stairs down: descend, or escape and win.
        if (m_depth >= DEPTH_TO_WIN)
        {
            m_escaped = true;
        }
        else
        {
            m_depth++;
            m_player.heal(5);
            buildLevel();
        }
    }
    else if (m_map.isFloor(nx, ny))
    {
        m_player.moveBy(dx, dy);
        monsterTurn();
    }
    // else: a wall - the move is wasted, no turn passes.
}

void Game::monsterTurn()
{
    for (Monster& m : m_monsters)
    {
        int px = m_player.x();
        int py = m_player.y();

        // Which way is the player? Each of these is -1, 0, or +1.
        int stepX = (px > m.x()) - (px < m.x());
        int stepY = (py > m.y()) - (py < m.y());

        // Step on whichever axis the player is further away along.
        int tx = m.x();
        int ty = m.y();
        if (std::abs(px - m.x()) >= std::abs(py - m.y()))
        {
            tx += stepX;
        }
        else
        {
            ty += stepY;
        }

        if (tx == px && ty == py)
        {
            m_player.takeDamage(1);   // bump into the player = attack
        }
        else if (m_map.isWalkable(tx, ty) && monsterIndexAt(tx, ty) == -1)
        {
            m.moveTo(tx, ty);
        }
    }
}

void Game::reset()
{
    m_depth = 1;
    m_player.fullHeal();
    m_escaped = false;
    buildLevel();
}

void Game::draw(RenderWindow& window)
{
    // The map, one Text per row.
    for (int y = 0; y < Map::HEIGHT; y++)
    {
        m_rowText.setString(m_map.row(y));
        m_rowText.setPosition({ MAP_X, MAP_Y + y * m_cellH });
        window.draw(m_rowText);
    }

    // The stairs, in cyan.
    for (int y = 0; y < Map::HEIGHT; y++)
    {
        for (int x = 0; x < Map::WIDTH; x++)
        {
            if (m_map.at(x, y) == '>')
            {
                m_entity.setString(">");
                m_entity.setFillColor(Color::Cyan);
                m_entity.setPosition({ MAP_X + x * m_cellW, MAP_Y + y * m_cellH });
                window.draw(m_entity);
            }
        }
    }

    // The monsters, in red.
    m_entity.setString("g");
    m_entity.setFillColor(Color::Red);
    for (const Monster& m : m_monsters)
    {
        m_entity.setPosition({ MAP_X + m.x() * m_cellW, MAP_Y + m.y() * m_cellH });
        window.draw(m_entity);
    }

    // The player, in yellow.
    m_entity.setString("@");
    m_entity.setFillColor(Color::Yellow);
    m_entity.setPosition({ MAP_X + m_player.x() * m_cellW, MAP_Y + m_player.y() * m_cellH });
    window.draw(m_entity);
}

bool Game::playerDead() const { return !m_player.isAlive(); }
bool Game::escaped() const { return m_escaped; }
int  Game::playerHp() const { return m_player.hp(); }
int  Game::depth() const { return m_depth; }
