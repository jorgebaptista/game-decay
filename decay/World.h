#pragma once
#include <random>
#include <string>
#include <vector>

struct Point {
    int x, y;
    bool operator==(Point p) const { return x == p.x && y == p.y; }
    Point operator+(Point p) const { return {x + p.x, y + p.y}; }
};
inline constexpr Point directions[] = {{0,-1}, {0,1}, {1,0}, {-1,0}};

struct Level {
    const char* name;
    int minEnemies, maxEnemies, minRows, maxRows, minCols, maxCols;
    int dayRadius, nightRadius, traps, recovery;
};

inline constexpr Level levels[] = {
    {"Easy",   4,  7, 10, 17, 13, 20, 8, 5, 2, 4},
    {"Normal", 7, 12, 17, 27, 17, 27, 7, 4, 4, 3},
    {"Hard",  15, 25, 30, 45, 30, 45, 6, 3, 7, 2}
};

/// Identical seeded rolls for the native and WebAssembly games.
struct Dice {
    std::mt19937 engine;
    int between(int low, int high) { return low + int(engine() % (high - low + 1)); }
    int d6() { return between(1, 6); }
    int pair() { return d6() + d6(); }
};

struct Enemy {
    Point pos;
    int skill, stamina;
};

/// The terrain holds walls and unclaimed objects. Actors move independently.
struct World {
    std::vector<std::string> tiles;
    std::vector<Enemy> goblins;

    void generate(const Level& level, Dice& dice);
    char at(Point p) const;
    int enemyAt(Point p) const;
    int moveEnemies(Point player, bool day, Dice& dice);
    std::string draw(Point player, int radius) const;
    std::string tracks(Point player) const;
};
