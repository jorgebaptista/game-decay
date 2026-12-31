#pragma once
#include "Player.h"
#include <map>

enum class Phase { Title, Map, Battle, Luck, Chest, Trap, Won, Lost, Quit };
enum class Overlay { None, Help, Restart, Quit };

using View = std::map<std::string,std::string>;

/// An input advances at most one decision. Only movement spends a world hour.
class Game {
public:
    explicit Game(unsigned seed) : dice{std::mt19937(seed)} {}
    void key(char input);
    View view() const;
    bool done() const { return phase == Phase::Quit; }

private:
    friend struct GameTest;
    static constexpr int nightSkillBonus = 1;
    static constexpr int nightStaminaCost = 4;
    static std::string nightModifiers();
    Dice dice;
    World world;
    Player player;
    Level level = levels[1];
    Phase phase = Phase::Title;
    Overlay overlay = Overlay::None;
    int turn = 0, target = -1, found = -1, round = 0, total = 0;
    bool dealt = false;
    std::string message, rolls;
    int luckyDamage(bool success) const;
    bool day() const { return turn % 24 < 12; }
    void start(int difficulty);
    void move(Point step);
    void finishMove();
    void battle(int enemy);
    void roll();
    void luck(bool spend);
    void finishRound();
    void hurt(int damage);
};
