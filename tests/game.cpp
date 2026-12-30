#include "Game.h"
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
        game.key('y');
        assert(game.phase == Phase::Won && hero.luck == 11);
    }

    static void generation() {
        for (char level : {'e','n','h'}) for (unsigned seed = 1; seed <= 100; ++seed) {
            Game game(seed);
            game.key(level);
            auto& w = game.world;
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
    GameTest::endings();
    GameTest::decisions();
    GameTest::generation();
    std::cout << "Game checks passed\n";
}
