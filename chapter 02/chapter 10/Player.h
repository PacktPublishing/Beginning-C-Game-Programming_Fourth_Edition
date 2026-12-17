#pragma once

// The hero. For now this is just a position on the grid. Next chapter it grows
// health and the rules that come with it.
class Player
{
public:
    Player();

    int x() const;
    int y() const;
    void placeAt(int x, int y);
    void moveBy(int dx, int dy);

private:
    int m_x = 0;
    int m_y = 0;
};
