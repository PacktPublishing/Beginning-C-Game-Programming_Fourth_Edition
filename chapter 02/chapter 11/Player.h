#pragma once

// The hero. In Chapter 10 this was only a position; here we give it health and
// the small rules that go with it - which is exactly why it is a class, not a
// plain data struct like the fireworks' Particle.
class Player
{
public:
    static constexpr int MAX_HP = 20;

    Player();

    int x() const;
    int y() const;
    void placeAt(int x, int y);
    void moveBy(int dx, int dy);

    int  hp() const;
    bool isAlive() const;
    void takeDamage(int amount);
    void heal(int amount);        // never past MAX_HP
    void fullHeal();

private:
    int m_x = 0;
    int m_y = 0;
    int m_hp = MAX_HP;
};
