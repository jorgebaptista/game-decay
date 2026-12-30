#include "World.h"
#include "Equipment.h"
#include <algorithm>
#include <cstdlib>

char World::at(Point p) const {
    if (p.y < 0 || p.y >= int(tiles.size()) || p.x < 0 || p.x >= int(tiles[p.y].size()))
        return '#';
    return tiles[p.y][p.x];
}

void World::generate(const Level& level, Dice& dice) {
    const int height = dice.between(level.minRows, level.maxRows);
    const int width = dice.between(level.minCols, level.maxCols);
    tiles.assign(height, std::string(width, '#'));
    goblins.clear();

    // Every open tile has a path north or west back to the starting corner.
    // Leave the top and left lanes clear, and at least every second row open.
    std::vector<Point> free;
    for (int y = 1; y < height - 1; ++y) {
        for (int x = 1; x < width - 1; ++x) {
            if (x > 1 && y % 2 == 0 && dice.between(1, 100) <= 12) continue;
            tiles[y][x] = '.';
            if (x != 1 || y != 1) free.push_back({x,y});
        }
    }

    auto place = [&]() {
        auto i = dice.between(0, int(free.size()) - 1);
        Point p = free[i];
        free[i] = free.back();
        free.pop_back();
        return p;
    };
    for (int n = dice.between(level.minEnemies, level.maxEnemies); n > 0; --n)
        goblins.push_back({place(), dice.d6() + 3, dice.pair() + 12});
    for (int i = 0; i < int(gear.size()) + level.traps; ++i) {
        auto p = place();
        tiles[p.y][p.x] = i < int(gear.size()) ? char('0' + i) : 'T';
    }
}

int World::enemyAt(Point p) const {
    for (int i = 0; i < int(goblins.size()); ++i)
        if (goblins[i].pos == p) return i;
    return -1;
}

int World::moveEnemies(Point player, bool day, Dice& dice) {
    for (auto& enemy : goblins) {
        if (dice.between(1,10) > (day ? 3 : 9)) continue;
        Point next = enemy.pos + directions[dice.between(0,1)];
        if (at(next) == '.' && enemyAt(next) < 0) enemy.pos = next;
    }
    return enemyAt(player);
}

std::string World::draw(Point player, int radius) const {
    std::string result;
    const int bottom = std::min(int(tiles.size()) - 1, player.y + radius);
    const int right = std::min(int(tiles[0].size()) - 1, player.x + radius);
    for (int y = std::max(0, player.y - radius); y <= bottom; ++y) {
        for (int x = std::max(0, player.x - radius); x <= right; ++x) {
            Point p{x,y};
            if (p == player) result += 'P';
            else if (enemyAt(p) >= 0) result += '@';
            else result += (at(p) == '#' || at(p) == '.') ? at(p) : '?';
        }
        if (y != bottom) result += '\n';
    }
    return result;
}

std::string World::tracks(Point player) const {
    if (goblins.empty()) return "";
    auto distance = [player](const Enemy& g) {
        return std::abs(g.pos.x - player.x) + std::abs(g.pos.y - player.y);
    };
    auto nearest = std::min_element(goblins.begin(), goblins.end(),
        [&](const Enemy& a, const Enemy& b) { return distance(a) < distance(b); });
    Point p = nearest->pos;
    std::string direction = p.y < player.y ? "north" : p.y > player.y ? "south" : "";
    if (p.x != player.x) direction += p.x < player.x ? "west" : "east";
    return "Tracks lead " + direction + ".";
}
