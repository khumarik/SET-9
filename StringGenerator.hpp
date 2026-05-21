#pragma once

#include <algorithm>
#include <random>
#include <string>
#include <vector>

#include "alphabet.hpp"

namespace set9 {

enum class ArrayKind { Random, ReverseSorted, NearlySorted, PrefixHeavy };

class StringGenerator {
public:
    explicit StringGenerator(unsigned seed = 42) : rng_(seed) {}

    std::vector<std::string> generate(ArrayKind kind, int count, int minLen = 10, int maxLen = 200) {
        std::vector<std::string> data;
        data.reserve(count);
        for (int i = 0; i < count; ++i) data.push_back(randomString(minLen, maxLen));
        if (kind == ArrayKind::Random) return data;
        std::sort(data.begin(), data.end());
        if (kind == ArrayKind::ReverseSorted) {
            std::reverse(data.begin(), data.end());
            return data;
        }
        if (kind == ArrayKind::NearlySorted) {
            const int swaps = std::max(1, count / 50);
            std::uniform_int_distribution<int> dist(0, count - 1);
            for (int s = 0; s < swaps; ++s) {
                const int i = dist(rng_);
                const int j = dist(rng_);
                std::swap(data[i], data[j]);
            }
        }
        return data;
    }

    std::vector<std::string> generatePrefixHeavy(int count, int sharedPrefixLen = 8) {
        std::vector<std::string> data;
        data.reserve(count);
        const std::string prefix = randomString(sharedPrefixLen, sharedPrefixLen);
        for (int i = 0; i < count; ++i) {
            std::string s = prefix + randomString(10, 200 - sharedPrefixLen);
            data.push_back(std::move(s));
        }
        return data;
    }

    std::vector<std::string> slice(const std::vector<std::string>& master, int count) {
        count = std::min(count, static_cast<int>(master.size()));
        return std::vector<std::string>(master.begin(), master.begin() + count);
    }

private:
    std::mt19937 rng_;

    std::string randomString(int minLen, int maxLen) {
        std::uniform_int_distribution<int> lenDist(minLen, maxLen);
        const int len = lenDist(rng_);
        std::string s;
        s.reserve(len);
        std::uniform_int_distribution<int> symDist(0, ALPHABET_SIZE - 1);
        for (int i = 0; i < len; ++i) s.push_back(ALPHABET[symDist(rng_)]);
        return s;
    }
};

}
