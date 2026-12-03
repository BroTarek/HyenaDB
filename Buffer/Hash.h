#ifndef HYENADB_HASH_H
#define HYENADB_HASH_H

#include <cstddef>
#include <cstdint>

// Hash functions used by the buffer table to map a page identity
// (buffer tag) to a bucket.

namespace hyena
{

// Final avalanche step of MurmurHash3: every input bit affects every output bit.
inline uint32_t Fmix32(uint32_t h)
{
    h ^= h >> 16;
    h *= 0x85ebca6bu;
    h ^= h >> 13;
    h *= 0xc2b2ae35u;
    h ^= h >> 16;
    return h;
}

// MurmurHash3 (x86, 32-bit) over an array of 32-bit words.
inline uint32_t HashWords(const uint32_t *words, size_t count, uint32_t seed = 0)
{
    const uint32_t c1 = 0xcc9e2d51u;
    const uint32_t c2 = 0x1b873593u;
    uint32_t h = seed;

    for (size_t i = 0; i < count; ++i)
    {
        uint32_t k = words[i];
        k *= c1;
        k = (k << 15) | (k >> 17);
        k *= c2;

        h ^= k;
        h = (h << 13) | (h >> 19);
        h = h * 5 + 0xe6546b64u;
    }

    h ^= static_cast<uint32_t>(count * sizeof(uint32_t));
    return Fmix32(h);
}

// Hash four integer fields (e.g. tablespace, database, relation, block number).
// Order matters, so (1,2,3,4) and (4,3,2,1) land in different buckets.
inline uint32_t HashTagFields(int one, int two, int three, int four, uint32_t seed = 0)
{
    const uint32_t words[4] = {
        static_cast<uint32_t>(one),
        static_cast<uint32_t>(two),
        static_cast<uint32_t>(three),
        static_cast<uint32_t>(four),
    };
    return HashWords(words, 4, seed);
}

// Map a hash to a bucket index in [0, bucketCount).
inline size_t BucketFor(uint32_t hash, size_t bucketCount)
{
    return bucketCount == 0 ? 0 : static_cast<size_t>(hash) % bucketCount;
}

} // namespace hyena

#endif // HYENADB_HASH_H
