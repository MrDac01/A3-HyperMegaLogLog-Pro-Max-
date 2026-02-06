#ifndef HASH_FUNC_GEN_H
#define HASH_FUNC_GEN_H

#include <string>
#include <cstdint>

class HashFuncGen {
private:
    uint32_t seed;

public:
    HashFuncGen(uint32_t seed = 0);

    // MurmurHash2
    uint32_t hash(const std::string& key) const;

    uint32_t polynomialHash(const std::string& key) const;
};

#endif