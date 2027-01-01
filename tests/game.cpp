#include "Game.h"
#include "Equipment.h"
#include <cassert>
#include <iostream>
#include <queue>
#include <set>

// Deterministic fixtures exercise the same input path as both front ends.
struct GameTest {
    static Game room() {
        Game game(42);
        game.key('n');
        game.world.tiles = {"#####", "#...#", "#...#", "#...#", "#####"};
        game.world.goblins = {{{3, 3}, 5, 10}};
        game.player.pos = {1, 1};
        return game;
    }

    static void finalObject() {
        for (char item : {'0', 'T'}) {
            Game game = room();
            game.world.tiles[1][2] = item;
            game.key('e');
            assert(game.phase == (item == 'T' ? Phase::Trap : Phase::Chest));
            game.key(item == 'T' ? 'n' : 'y');
            assert(game.world.tiles[1][2] == '.');
            assert(game.phase == Phase::Map);
            assert(game.turn == 1);
            if (item == '0') assert(game.player.gear == 0);
            game.key('s');
            assert(game.turn == 2);
        }
    }

    static void chestArt() {
        std::set<std::string> drawings;
        for (size_t i = 0; i < gear.size(); ++i) {
            Game game = room();
            game.world.tiles[1][2] = char('0' + i);
            game.key('e');
            const auto view = game.view();
            assert(view.at("heading") == gear[i].name);
            assert(view.at("art").find(gear[i].art) == 0);
            assert(view.at("closedChest") != view.at("art"));
            assert(drawings.insert(view.at("art")).second);
            assert(game.turn == 0);
            game.key('y');
            assert(game.player.gear == int(i) && game.turn == 1);
        }
    }

    static void swapPreview() {
        Game game = room();
        game.player.skill = 9;
        game.player.maxStamina = 19;
        game.player.maxLuck = 9;
        game.player.equip(3); // Bulwark
        game.world.tiles[1][2] = '4'; // Magic Sword
        game.key('e');
        const auto view = game.view();
        assert(view.at("message").find("Replace Bulwark?") == 0);
        assert(view.at("detail") == "Skill        7 -> 19 (+12)\n"
                                     "Max stamina 34 -> 14 (-20)\n"
                                     "Max luck     7 ->  6 (-1)");
        Game keep = game;
        keep.key('n');
        assert(keep.player.gear == 3 && keep.player.maxStamina == 34);
        game.key('y');
        assert(game.player.skill == 19 && game.player.maxStamina == 14 && game.player.maxLuck == 6);
        game = room();
        game.player.equip(0);
        game.world.tiles[1][2] = '2'; // Axe
        game.key('e');
        assert(game.view().at("detail").find(" (0)") != std::string::npos);
    }

    static void nightCombat() {
        Game beforeDusk = room();
        beforeDusk.world.goblins = {{{2,1}, 5, 18}};
        beforeDusk.player.skill = 20;
        beforeDusk.turn = 10;
        Game atDusk = beforeDusk;
        atDusk.turn = 11;
        Game atDawn = beforeDusk;
        atDawn.turn = 23;
        beforeDusk.key('e');
        atDusk.key('e');
        atDawn.key('e');
        const auto day = beforeDusk.view();
        const auto night = atDusk.view();
        assert(day.at("period") == "day" && night.at("period") == "night");
        assert(day.at("art") != night.at("art"));
        assert(day.at("detail") == "Goblin skill 5  |  Stamina 18");
        assert(night.at("detail") == "Goblin skill 6  |  Stamina 14");
        assert(atDawn.view().at("detail") == day.at("detail"));
        assert(night.at("message").find("+1 skill, -4 stamina") != std::string::npos);
        atDusk.key('?');
        atDusk.key(' ');
        assert(atDusk.view().at("detail") == night.at("detail"));
        auto dice = beforeDusk.dice;
        const auto heroRoll = std::to_string(dice.pair() + beforeDusk.player.skill);
        const int baseRoll = dice.pair() + 5;
        beforeDusk.key(' ');
        atDusk.key(' ');
        assert(atDusk.view().at("art") == night.at("art"));
        const auto prefix = "You " + heroRoll + "  vs  Goblin ";
        assert(beforeDusk.view().at("rolls") == prefix + std::to_string(baseRoll));
        assert(atDusk.view().at("rolls") == prefix + std::to_string(baseRoll + 1));
        atDusk.key('n');
        assert(atDusk.view().at("detail") == "Goblin skill 6  |  Stamina 12");
        assert(atDusk.turn == 12);
    }

    static void endings() {
        Game game = room();
        game.world.goblins = {{{2, 1}, 0, 1}};
        game.player.skill = 20;
        game.key('e');
        assert(game.phase == Phase::Battle);
        game.key(' ');
        assert(game.phase == Phase::Won && game.world.goblins.empty());
        game.key('r');
        assert(game.phase == Phase::Title);
        game.key('h');
        assert(game.turn == 0 && game.world.goblins.size() >= 15);
        game.player.stamina = 2;
        game.key('w');
        assert(game.phase == Phase::Lost);
        game.key('q');
        assert(game.phase == Phase::Quit);
    }

    static void decisions() {
        Game game = room();
        game.key('?');
        game.key('n');
        assert(game.overlay == Overlay::Help && game.turn == 0);
        game.key(' ');
        game.key('r');
        game.key('n');
        assert(game.phase == Phase::Map && game.overlay == Overlay::None);
        game.turn = 11;
        game.key('w');
        assert(!game.day() && game.turn == 12);
        assert(game.view().at("detail").find("more often") != std::string::npos);
        game.turn = 23;
        game.key('w');
        assert(game.day() && game.turn == 24);

        game = room();
        game.player.luck = 0;
        game.player.stamina = 4;
        game.world.tiles[1][2] = 'T';
        game.key('e');
        assert(game.phase == Phase::Lost && game.player.luck == 0);
        game = room();
        game.player.luck = 12;
        game.player.stamina = 3;
        game.world.tiles[1][2] = 'T';
        game.key('e');
        game.key('y');
        assert(game.player.stamina == 1 && game.player.luck == 11);

        game = room();
        auto& hero = game.player;
        int baseSkill = hero.skill, baseStamina = hero.maxStamina;
        hero.equip(3);
        assert(hero.maxStamina == baseStamina + 15);
        hero.equip(4);
        assert(hero.maxStamina == baseStamina - 5 && hero.stamina <= hero.maxStamina);
        assert(hero.skill == baseSkill + 10);
        game.world.goblins = {{{2,1}, 0, 4}};
        hero.luck = 12;
        game.key('e');
        game.key(' ');
        assert(game.phase == Phase::Luck);
        assert(game.view().at("rolls").find("vs  Goblin") != std::string::npos);
        assert(game.view().at("risk") == "Spend 1 luck to deal 4 damage on success or 1 on failure.");
        game.key('y');
        assert(game.phase == Phase::Won && hero.luck == 11);

        game = room();
        game.world.goblins = {{{2,1}, 30, 10}};
        game.key('e');
        assert(!game.view().count("rolls"));
        game.key(' ');
        assert(game.view().at("risk") == "Spend 1 luck to take 1 damage on success or 3 on failure.");
        game.key('n');
        assert(!game.view().count("risk"));
        assert(game.view().at("rolls").find("Last roll") == 0);
    }

    static void camera() {
        for (char mode : {'e', 'n', 'h'}) {
            Game game(42);
            game.key(mode);
            game.world.tiles.assign(23, std::string(23, '.'));
            game.world.goblins = {{{16, 11}, 5, 10}};
            const int r = game.level.dayRadius;
            const int side = 2 * r + 1;
            for (Point position : {Point{1,1}, {21,1}, {1,21}, {21,21}, {11,11}}) {
                game.player.pos = position;
                for (int turn : {0, 11, 12, 23, 24}) {
                    game.turn = turn;
                    auto view = game.view();
                    auto board = view.at("board");
                    assert(view.at("gridSize") == std::to_string(side));
                    const int sight = game.day() ? r : game.level.nightRadius;
                    if (position.x == 11) {
                        assert(board.find('\n') == size_t(2 * sight + 1));
                        assert((board.find('@') != std::string::npos) == (sight >= 5));
                    } else {
                        // Keep the edge in view. Don't pad the map to force P to the centre.
                        const int width = sight + 2;
                        const int row = position.y == 1 ? 1 : sight;
                        const int col = position.x == 1 ? 1 : sight;
                        assert(board.find('P') == size_t(row * (width + 1) + col));
                    }
                    if (turn == 11) assert(view.at("change") == "Dusk in 1 move");
                    if (turn == 12) assert(view.at("change") == "Dawn in 12 moves");
                    if (turn == 23) assert(view.at("change") == "Dawn in 1 move");
                    if (turn == 24) assert(view.at("change") == "Dusk in 12 moves");
                }
            }
        }
    }

    static void generation() {
        for (char level : {'e','n','h'}) for (unsigned seed = 1; seed <= 100; ++seed) {
            Game game(seed);
            game.key(level);
            auto& w = game.world;
            assert(int(w.goblins.size()) >= game.level.minEnemies);
            assert(int(w.goblins.size()) <= game.level.maxEnemies);
            std::queue<Point> visit;
            std::set<std::pair<int,int>> reached;
            visit.push(game.player.pos);
            int objects = 0;
            while (!visit.empty()) {
                auto p = visit.front();
                visit.pop();
                if (w.at(p) == '#' || !reached.emplace(p.x, p.y).second) continue;
                if (w.at(p) != '.') ++objects;
                for (auto d : directions) visit.push(p + d);
            }
            assert(objects == (level == 'e' ? 8 : level == 'n' ? 10 : 13));
            for (auto& g : w.goblins) {
                assert(reached.count({g.pos.x, g.pos.y}));
                assert(w.at(g.pos) == '.' && !(g.pos == game.player.pos));
            }
        }
    }
};

int main() {
    GameTest::finalObject();
    GameTest::chestArt();
    GameTest::swapPreview();
    GameTest::nightCombat();
    GameTest::endings();
    GameTest::decisions();
    GameTest::camera();
    GameTest::generation();
    std::cout << "Game checks passed\n";
}
