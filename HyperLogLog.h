#ifndef HYPERLOGLOG_H
#define HYPERLOGLOG_H

#include <vector>
#include <string>
#include <cstdint>
#include <cmath>
#include "HashFuncGen.h"

class HyperLogLog {
private:
    uint8_t b;
    uint32_t m;
    std::vector<uint8_t> registers;
    HashFuncGen hash_func;
    
    uint8_t leadingZeros(uint32_t hash_value, uint8_t skip_bits) const;
    
    double getAlphaM() const;

public:
    HyperLogLog(uint8_t precision = 14);
    
    void add(const std::string& item);
    
    uint64_t estimate() const;
    
    void clear();
    
    uint8_t getPrecision() const { return b; }
    uint32_t getRegisterCount() const { return m; }
};

#endif