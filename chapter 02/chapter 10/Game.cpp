#include "Game.h"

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

    newLevel();
}

void Game::newLevel()
{
    m_map.generateCave(m_random);

    // Drop the player on a random floor tile.
    do
    {
        m_player.placeAt(m_random.range(1, Map::WIDTH - 2),
                         m_random.range(1, Map::HEIGHT - 2));
    } while (!m_map.isFloor(m_player.x(), m_player.y()));
}

void Game::movePlayer(int dx, int dy)
{
    int nx = m_player.x() + dx;
    int ny = m_player.y() + dy;
    if (m_map.isFloor(nx, ny))
    {
        m_player.moveBy(dx, dy);
    }
    // else: a wall - the move is blocked.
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

    // The player, a yellow '@'.
    m_entity.setString("@");
    m_entity.setFillColor(Color::Yellow);
    m_entity.setPosition({ MAP_X + m_player.x() * m_cellW, MAP_Y + m_player.y() * m_cellH });
    window.draw(m_entity);
}
