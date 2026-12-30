#pragma once
#include <array>

struct Equipment {
    const char* name;
    int skill, stamina, luck;
};

inline constexpr std::array<Equipment,6> gear{{
    {"Simple Sword", 2, 0, 0},
    {"Lucky Necklace", 0, 0, 2},
    {"Axe", 4, -2, 0},
    {"Bulwark", -2, 15, -2},
    {"Magic Sword", 10, -5, -3},
    {"Magic Wand", 5, -1, -1}
}};
