#include "HashFuncGen.h"
#include <cstring>

HashFuncGen::HashFuncGen(uint32_t seed) : seed(seed) {}

uint32_t HashFuncGen::hash(const std::string& key) const {
    const uint8_t* data = reinterpret_cast<const uint8_t*>(key.data());
    int len = static_cast<int>(key.size());

    const uint32_t m = 0x5bd1e995;
    const int r = 24;

    uint32_t h = seed ^ static_cast<uint32_t>(len);

    while (len >= 4) {
        uint32_t k;
        std::memcpy(&k, data, sizeof(uint32_t));

        k *= m;
        k ^= k >> r;
        k *= m;

        h *= m;
        h ^= k;

        data += 4;
        len -= 4;
    }

    switch (len) {
        case 3:
            h ^= static_cast<uint32_t>(data[2]) << 16;
        case 2:
            h ^= static_cast<uint32_t>(data[1]) << 8;
        case 1:
            h ^= static_cast<uint32_t>(data[0]);
            h *= m;
        default:
            break;
    }

    h ^= h >> 13;
    h *= m;
    h ^= h >> 15;

    return h;
}

uint32_t HashFuncGen::polynomialHash(const std::string& key) const {
    const uint32_t p = 31;
    uint32_t hash_value = seed;

    for (char c : key) {
        hash_value = hash_value * p + c;
    }

    return hash_value;
}