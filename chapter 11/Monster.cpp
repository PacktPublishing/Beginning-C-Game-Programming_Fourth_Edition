#include "Monster.h"

Monster::Monster(int x, int y, int hp)
    : m_x(x)
    , m_y(y)
    , m_hp(hp)
{
}

int Monster::x() const { return m_x; }
int Monster::y() const { return m_y; }

void Monster::moveTo(int x, int y)
{
    m_x = x;
    m_y = y;
}

int  Monster::hp() const { return m_hp; }
bool Monster::isAlive() const { return m_hp > 0; }

void Monster::takeDamage(int amount)
{
    m_hp -= amount;
}
