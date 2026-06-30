/*
 * WELL512 pseudo-random number generation code taken from Chris Lomont
 * https://www.lomont.org/papers/2008/Lomont_PRNG_2008.pdf
 */

#pragma once

#include <SharedDefines.hpp>

#include <cstdint>

class Well512
{
public:
    Well512();
    ~Well512() = default;

    uint32_t GetNewSeed() const;

    void Seed(uint32_t seed);

    uint32_t operator()();

private:
    uint32_t m_index = 0;
    uint32_t m_seed = 0;
    uint32_t m_state[16] = { 0 };

    Well512(const Well512&) = delete;
    Well512(Well512&&) = delete;

    Well512& operator=(const Well512&) = delete;
    Well512& operator=(Well512&&) = delete;
};
