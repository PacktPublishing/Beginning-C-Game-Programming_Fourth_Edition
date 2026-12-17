#include "Random.h"

Random::Random()
    : m_rng(std::random_device{}())
{
}

int Random::range(int low, int high)
{
    std::uniform_int_distribution<int> dist(low, high);
    return dist(m_rng);
}

bool Random::chance(int percent)
{
    return range(1, 100) <= percent;
}
