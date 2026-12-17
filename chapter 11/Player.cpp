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

int  Player::hp() const { return m_hp; }
bool Player::isAlive() const { return m_hp > 0; }

void Player::takeDamage(int amount)
{
    m_hp -= amount;
}

void Player::heal(int amount)
{
    m_hp += amount;
    if (m_hp > MAX_HP)
    {
        m_hp = MAX_HP;
    }
}

void Player::fullHeal()
{
    m_hp = MAX_HP;
}
