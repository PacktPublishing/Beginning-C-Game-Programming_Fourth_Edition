#pragma once

#include <random>

// Hands out good random numbers. One Random object owns the one Mersenne
// Twister generator; everything that needs randomness is handed this object
// (by reference) and asks it for numbers - never making its own.
class Random
{
public:
    Random();                       // seeds itself on creation

    int range(int low, int high);   // an even number from low to high, inclusive
    bool chance(int percent);       // true 'percent' times out of 100

private:
    std::mt19937 m_rng;             // the Mersenne Twister
};
