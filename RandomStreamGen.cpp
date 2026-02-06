#include "RandomStreamGen.h"

RandomStreamGen::RandomStreamGen(size_t stream_size, unsigned int seed)
    : rng(seed),
      char_dist(0, alphabet.size() - 1),
      len_dist(1, 30),
      total_size(stream_size) {
}

std::string RandomStreamGen::generateString() {
    int length = len_dist(rng);
    std::string result;
    result.reserve(length);

    for (int i = 0; i < length; ++i) {
        result += alphabet[char_dist(rng)];
    }

    return result;
}

void RandomStreamGen::generateFullStream() {
    full_stream.clear();
    full_stream.reserve(total_size);

    for (size_t i = 0; i < total_size; ++i) {
        full_stream.push_back(generateString());
    }
}

std::vector<std::string> RandomStreamGen::getStreamPart(double percentage) {
    size_t target_size = static_cast<size_t>(total_size * percentage / 100.0);
    return getStreamUpTo(target_size);
}

std::vector<std::string> RandomStreamGen::getStreamUpTo(size_t index) {
    if (index > full_stream.size()) {
        index = full_stream.size();
    }
    return std::vector<std::string>(full_stream.begin(), full_stream.begin() + index);
}