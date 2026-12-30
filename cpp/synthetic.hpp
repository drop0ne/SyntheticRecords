#ifndef SYNTHETIC_HPP
#define SYNTHETIC_HPP
#include <cstdint>
#include <string>

namespace synthetic {
inline std::string record(std::uint32_t seed, std::uint32_t index) {
    static constexpr const char *terms[][8] = {
        {"red","amber","blue","green","silver","gray","white","gold"},
        {"fox","deer","owl","hawk","hare","otter","bear","wolf"},
        {"visits","crosses","leaves","sees","finds","enters","nears","explores"},
        {"lake","hill","grove","field","river","valley","forest","meadow"}
    };
    std::uint32_t x = seed + 2654435761u * index;
    std::string line;
    for (const auto &words : terms) {
        x = 1664525u * x + 1013904223u;
        if (!line.empty()) line += ' ';
        line += words[x >> 29];
    }
    line += '.';
    return line;
}
}
#endif
