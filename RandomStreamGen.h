#ifndef RANDOM_STREAM_GEN_H
#define RANDOM_STREAM_GEN_H

#include <string>
#include <vector>
#include <random>

class RandomStreamGen {
private:
    const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-";

    std::mt19937 rng;
    std::uniform_int_distribution<int> char_dist;
    std::uniform_int_distribution<int> len_dist;

    std::vector<std::string> full_stream;
    size_t total_size;

public:
    RandomStreamGen(size_t stream_size, unsigned int seed = std::random_device{}());

    std::string generateString();

    void generateFullStream();

    // Получение части потока (в процентах)
    std::vector<std::string> getStreamPart(double percentage);

    // Получение части потока по индексу
    std::vector<std::string> getStreamUpTo(size_t index);

    const std::vector<std::string>& getFullStream() const { return full_stream; }
    size_t getStreamSize() const { return total_size; }
};

#endif