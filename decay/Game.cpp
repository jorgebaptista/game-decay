#include "Game.h"
#include "Equipment.h"
#include <algorithm>
#include <cctype>

using std::to_string;

void Game::start(int difficulty) {
    level = levels[difficulty];
    world.generate(level, dice);
    total = int(world.goblins.size());
    turn = 0;
    player = Player{};
    player.skill = 6 + dice.d6();
    player.stamina = player.maxStamina = 12 + dice.pair();
    player.luck = player.maxLuck = 6 + dice.d6();
    phase = Phase::Map;
    message = "You swore to free the village. Defeat every goblin.";
}

void Game::key(char input) {
    const char key = char(std::tolower(static_cast<unsigned char>(input)));
    if (done()) return;
    if (overlay != Overlay::None) {
        if (overlay == Overlay::Help) {
            if (key == '?' || key == ' ' || key == 27) overlay = Overlay::None;
        } else if (key == 'y' || key == 'n' || key == 27) {
            if (key == 'y') phase = overlay == Overlay::Restart ? Phase::Title : Phase::Quit;
            overlay = Overlay::None;
        }
        return;
    }
    const bool playing = phase != Phase::Title && phase != Phase::Won && phase != Phase::Lost;
    if (key == '?') overlay = Overlay::Help;
    else if (key == 'q' || (playing && key == 27)) {
        if (playing) overlay = Overlay::Quit;
        else phase = Phase::Quit;
    } else if (key == 'r') {
        if (playing) overlay = Overlay::Restart;
        else phase = Phase::Title;
    } else if (phase == Phase::Title) {
        if (key == 'e') start(0);
        if (key == 'n' || key == ' ') start(1);
        if (key == 'h') start(2);
    } else if (phase == Phase::Map) {
        const auto i = std::string("nsew").find(key);
        if (i != std::string::npos) move(directions[i]);
    } else if (phase == Phase::Battle && key == ' ') {
        roll();
    } else if (key == 'y' || key == 'n') {
        if (phase == Phase::Chest) {
            if (key == 'y') player.equip(found);
            message = std::string(key == 'y' ? "Equipped " : "Left behind ") + gear[found].name + ".";
            finishMove();
        } else if (phase == Phase::Luck || phase == Phase::Trap) {
            luck(key == 'y');
        }
    }
}

void Game::hurt(int damage) {
    player.stamina = std::max(0, player.stamina - damage);
    if (!player.stamina) phase = Phase::Lost;
}

void Game::move(Point step) {
    Point next = player.pos + step;
    const char tile = world.at(next);
    message.clear();
    if (tile == '#') {
        message = "You hit a wall. Lost 2 stamina.";
        hurt(2);
    } else {
        player.pos = next;
        int enemy = world.enemyAt(next);
        if (enemy >= 0) {
            ++turn;
            battle(enemy);
            return;
        }
        if (tile != '.') {
            // Consume exactly this square. No iterator or equipment pointer outlives it.
            world.tiles[next.y][next.x] = '.';
            if (tile == 'T') {
                phase = Phase::Trap;
                message = "A snare! Lose 4 stamina. Luck can cut the loss to 2 or raise it to 5.";
                if (!player.luck) luck(false);
            } else {
                found = tile - '0';
                phase = Phase::Chest;
            }
            return;
        }
    }
    finishMove();
}

void Game::finishMove() {
    const bool wasDay = day();
    ++turn;
    if (!player.stamina) return;
    phase = Phase::Map;
    int enemy = world.moveEnemies(player.pos, wasDay, dice);
    if (enemy >= 0) battle(enemy);
}

std::string Game::nightModifiers() {
    return "+" + to_string(nightSkillBonus) + " skill, -" + to_string(nightStaminaCost) + " stamina";
}

void Game::battle(int enemy) {
    target = enemy;
    phase = Phase::Battle;
    round = 1;
    rolls.clear();
    if (!message.empty()) message += " ";
    if (day()) {
        message += "A goblin blocks your path.";
    } else {
        // The encounter hour is fixed. Apply the trade-off only on entry.
        auto& goblin = world.goblins[target];
        goblin.skill += nightSkillBonus;
        goblin.stamina = std::max(1, goblin.stamina - nightStaminaCost);
        message += "A goblin attacks!\n(" + nightModifiers() + ")";
    }
}

void Game::roll() {
    auto& enemy = world.goblins[target];
    const int heroRoll = dice.pair() + player.skill;
    const int foeRoll = dice.pair() + enemy.skill;
    rolls = "You " + to_string(heroRoll) + "  vs  Goblin " + to_string(foeRoll);
    message.clear();
    if (heroRoll == foeRoll) {
        message += "Draw. Neither takes damage.";
        ++round;
        return;
    }
    dealt = heroRoll > foeRoll;
    if (player.luck && (!dealt || enemy.stamina > 2)) {
        message = dealt ? "You hit for 2 damage." : "You take 2 damage.";
        phase = Phase::Luck;
    } else {
        luck(false);
    }
}

int Game::luckyDamage(bool success) const {
    if (phase == Phase::Trap) return success ? 2 : 5;
    if (dealt) return success ? 4 : 1;
    return success ? 1 : 3;
}

void Game::luck(bool spend) {
    const bool trap = phase == Phase::Trap;
    int damage = trap ? 4 : 2;
    if (spend && player.luck > 0) {
        const int check = dice.pair();
        const bool lucky = check <= player.luck;
        --player.luck;
        message = "Luck roll " + to_string(check) + (lucky ? " passed. " : " failed. ");
        damage = luckyDamage(lucky);
    } else if (trap) message = "Snared. ";
    else if (phase == Phase::Luck) message = "";
    if (trap || !dealt) {
        message += "Lost " + to_string(damage) + " stamina.";
        hurt(damage);
    } else {
        message += "Dealt " + to_string(damage) + " damage.";
        world.goblins[target].stamina -= damage;
    }
    if (trap) finishMove();
    else finishRound();
}

void Game::finishRound() {
    if (!player.stamina) return;
    if (world.goblins[target].stamina > 0) {
        phase = Phase::Battle;
        ++round;
        return;
    }
    world.goblins.erase(world.goblins.begin() + target);
    target = -1;
    if (world.goblins.empty()) {
        phase = Phase::Won;
        message = "The last goblin falls. The village bells ring for you.";
    } else {
        const int before = player.stamina;
        player.recover(level.recovery);
        message = "Goblin defeated. Recovered " + to_string(player.stamina - before) + " stamina.";
        phase = Phase::Map;
    }
}
