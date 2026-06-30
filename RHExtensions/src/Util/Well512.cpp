/*
 * WELL512 pseudo-random number generation code taken from Chris Lomont
 * https://www.lomont.org/papers/2008/Lomont_PRNG_2008.pdf
 */

#include <Util/Logger.hpp>
#include <Util/Well512.hpp>

#include <random>

Well512::Well512()
{
    Seed(std::random_device{}());

    LOG_INFO("[Well512] Pseudo-random Number Generator initialized with seed: %u", m_seed);
}

uint32_t Well512::GetNewSeed() const
{
    return std::random_device{}();
}

uint32_t Well512::operator()()
{
    uint32_t a = m_state[m_index];
    uint32_t c = m_state[(m_index + 13) & 15];
    uint32_t b = a ^ c ^ (a << 16) ^ (c << 15);

    c = m_state[(m_index + 9) & 15];
    c ^= (c >> 11);
    a = m_state[m_index] = b ^ c;

    uint32_t d = a ^ ((a << 5) & 0xDA442D24UL);

    m_index = (m_index + 15) & 15;

    a = m_state[m_index];

    m_state[m_index] = a ^ b ^ d ^ (a << 2) ^ (b << 18) ^ (c << 28);

    return m_state[m_index];
}

void Well512::Seed(uint32_t seed)
{
    uint32_t x = seed;

    m_seed = seed;

    for (size_t i = 0; i < 16; i++)
    {
        x = 1812433253u * (x ^ (x >> 30)) + static_cast<uint32_t>(i + 1);

        m_state[i] = x;
    }
}
