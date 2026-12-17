#pragma once

// A single foe: a position and some health, with the same small rules as the
// player. Like the player, it is a class because it guards a rule - its health,
// and whether it is still alive.
class Monster
{
public:
    Monster(int x, int y, int hp);

    int x() const;
    int y() const;
    void moveTo(int x, int y);

    int  hp() const;
    bool isAlive() const;
    void takeDamage(int amount);

private:
    int m_x;
    int m_y;
    int m_hp;
};
