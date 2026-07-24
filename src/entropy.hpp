#pragma once

#include <string>
#include <cmath>
#include <unordered_map>

namespace envguard{
    inline double entropy(const std::string& str){
        if (str.empty()) return 0.0;
        std::unordered_map<char, int> freq;
        for (char c : str) freq[c]++;
        double res = 0.0;
        for (const auto& pair : freq) {
            double p = static_cast<double>(pair.second) / str.size();
            res -= p * std::log2(p);
        }
        return res;
    }
}