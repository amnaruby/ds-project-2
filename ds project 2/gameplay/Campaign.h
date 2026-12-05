#pragma once
#include <array>
#include <filesystem>
struct Campaign
{
    std::array<int, 10> best{};
    bool unlocked(int i) const
    {
        return i >= 0 && i < 10 && (i == 0 || best[i - 1] > 0 || best[i] > 0);
    }
    bool load(const std::filesystem::path &file);
    bool award(int index, int stars, const std::filesystem::path &file);
    static std::filesystem::path location();
};
