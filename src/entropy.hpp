#pragma once

#include <string>
#include <cmath>
#include <unordered_map>

namespace envguard {

// Shannon entropy in bits per character.
inline double shannon_entropy(const std::string& s) {
    if (s.empty()) return 0.0;

    std::unordered_map<char, int> freq;
    for (char c : s) freq[c]++;

    double entropy = 0.0;
    const double len = static_cast<double>(s.size());
    for (const auto& [ch, count] : freq) {
        double p = count / len;
        entropy -= p * std::log2(p);
    }
    return entropy;
}

} // namespace envguard
