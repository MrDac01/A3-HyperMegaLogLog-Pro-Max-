#include "HyperLogLog.h"
#include <algorithm>
#include <cmath>

HyperLogLog::HyperLogLog(uint8_t precision) 
    : b(precision), 
      m(1 << precision),
      registers(1 << precision, 0),
      hash_func(12345) {
}

uint8_t HyperLogLog::leadingZeros(uint32_t hash_value, uint8_t skip_bits) const {
    // Пропускаем первые skip_bits бит (они используются для индекса)
    hash_value <<= skip_bits;
    
    if (hash_value == 0) {
        return 32 - skip_bits + 1;
    }
    
    uint8_t leading = 1;
    while ((hash_value & 0x80000000) == 0 && leading <= (32 - skip_bits)) {
        leading++;
        hash_value <<= 1;
    }
    
    return leading;
}

double HyperLogLog::getAlphaM() const {
    switch (m) {
        case 16:
            return 0.673;
        case 32:
            return 0.697;
        case 64:
            return 0.709;
        default:
            return 0.7213 / (1.0 + 1.079 / m);
    }
}

void HyperLogLog::add(const std::string& item) {
    uint32_t hash_value = hash_func.hash(item);
    
    // Первые b бит - индекс регистра
    uint32_t index = hash_value >> (32 - b);
    
    // Оставшиеся биты - для подсчета лидирующих нулей
    uint8_t leading = leadingZeros(hash_value, b);
    
    // Обновляем регистр максимальным значением
    if (leading > registers[index]) {
        registers[index] = leading;
    }
}

uint64_t HyperLogLog::estimate() const {
    double sum = 0.0;
    int zero_count = 0;
    
    for (uint32_t i = 0; i < m; ++i) {
        sum += 1.0 / (1ULL << registers[i]);
        if (registers[i] == 0) {
            zero_count++;
        }
    }
    
    double alpha = getAlphaM();
    double estimate = alpha * m * m / sum;
    
    // Коррекция для малых значений
    if (estimate <= 2.5 * m) {
        if (zero_count != 0) {
            estimate = m * std::log(static_cast<double>(m) / zero_count);
        }
    }
    // Коррекция для больших значений
    else if (estimate > (1.0/30.0) * (1ULL << 32)) {
        estimate = -(1ULL << 32) * std::log(1.0 - estimate / (1ULL << 32));
    }
    
    return static_cast<uint64_t>(estimate);
}

void HyperLogLog::clear() {
    std::fill(registers.begin(), registers.end(), 0);
}