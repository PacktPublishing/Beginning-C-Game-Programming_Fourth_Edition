#include "Player.h"

Player::Player() = default;

int Player::x() const { return m_x; }
int Player::y() const { return m_y; }

void Player::placeAt(int x, int y)
{
    m_x = x;
    m_y = y;
}

void Player::moveBy(int dx, int dy)
{
    m_x += dx;
    m_y += dy;
}
