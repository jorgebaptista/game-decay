#include "Game.h"
#include "Equipment.h"

namespace {
using std::string;
using std::to_string;

const char* title = R"( ####   #####   ####    #    #   #
 #   #  #      #       # #    # #
 #   #  ####   #      #   #    #
 #   #  #      #      #####    #
 ####   #####   ####  #   #    #  )";

const char* knight = R"(        _
      _|+|_       /|
     /=====\\    / /
     |:[ ]:|   / /
   __|__V__|__/ /
  /  \     / /_/
 /____\___/(_+_)
    |  +  | //
    |_____|/ )";

const char* goblin = R"(         ,---.
       .'  /  `.
`-.___/  //     \___.-'
 \ `.  `-.   .-'  .' /
  \_|   >     <   |_/    /\
    (     /_\     )     /  \
     \_ V-._.-V _/      | /|
      /`-------'\       |/ |
   .-/  |  x  |  \-.___=+==+=
  (__)  |==O==|  `------(__)
     /__|_____|__\       ()
       /_/   \_\)";

const char* nightGoblin = R"(         ,---.
       .'  /  `.         /\
`-.___/  //     \___.-' /  \
 \ `.  `-.___.-'  .' /  | /|
  \_|  \_*> <*_/  |_/   |/ |
    ( \   /_\   / )    =+==+=
     \_ Vv^v^vV _/    __(__)
     ./`-------'\.__/ .-' ()
   ./   |  x  |  `---'
  (__)  |==O==|  |
    /___|_____|___\
     _/_/     \_\_)";

const char* closedChest = R"(    .----.-----.----.
   /____/_______\____\
   |====|==[o]==|====|
   | :  |  '-'  |  : |
   |____|_______|____|
    '--'         '--')";

const char* openChest = R"(    .----.-----.----.
   /____/_______\____\
   | .-------------. |
   |/  * .  +  . *  \|
  /__o___o___o___o____\
  |=====|==[o]==|=====|
  |_____|_______|_____|
   '--'           '--')";

const char* snare = R"(      \ | /
    --  *  --
      / | \
   V V V V V V
    \_______/
     ^ ^ ^ ^ )";

const char* village = R"(         |>
       __|__    +
      /_____\  /\
   /\ |  o  | /__\
  /__\|     | |[]|
  |[]||  n  |_|  |
 ~~~~~~~~~~~~~~~~~~)";

const char* grave = R"(         +
       __|__
      /     \
     |  RIP  |
     |       |
   \_|_______|_/
    ~~~~~~~~~~~)";

string signedValue(int n) { return (n > 0 ? "+" : "") + to_string(n); }

string comparison(const Player& current, int found) {
    Player after = current;
    after.equip(found);
    auto row = [](const char* label, int before, int next) {
        return string(label) + (before < 10 ? " " : "") + to_string(before)
            + " -> " + (next < 10 ? " " : "") + to_string(next)
            + " (" + signedValue(next - before) + ")";
    };
    return row("Skill       ", current.skill, after.skill) + "\n"
         + row("Max stamina ", current.maxStamina, after.maxStamina) + "\n"
         + row("Max luck    ", current.maxLuck, after.maxLuck);
}
}

// The two renderers consume the same copy, drawings, counters and legal actions.
View Game::view() const {
    View v;
    auto scene = [&](string name, string heading, string art, string actions) {
        v["scene"] = name;
        v["heading"] = heading;
        v["art"] = art;
        v["actions"] = actions;
    };
    if (overlay == Overlay::Help) {
        scene("help", "How to play", "", " :Return");
        v["message"] =
            "P is you. Hunt every @ goblin to save the village.\n"
            "Move with arrows or N S E W. Walls (#) cost 2 stamina.\n"
            "A ? hides gear or a trap. New gear replaces the old.\n"
            "At night you see less and goblins move more often.\n"
            "Night goblins start with " + nightModifiers() + ".\n"
            "Each side rolls two dice plus skill. Higher hits for 2.\n"
            "Spend 1 luck to try for a better result. Roll at or below\n"
            "your current luck to succeed. A failed check hurts you.\n"
            "Recover some stamina after each fight. At zero you die.\n"
            "Enter or Space rolls. Y or N answers. R restarts. Q quits.";
        return v;
    }
    if (overlay != Overlay::None) {
        scene("confirm", overlay == Overlay::Restart ? "Restart?" : "Quit this run?",
              "", "y:Yes|n:Go back");
        v["message"] = "Your current progress will be lost.";
        return v;
    }
    if (phase == Phase::Title || done()) {
        scene(done() ? "quit" : "title", "Decay", string(title) + "\n\n" + knight,
              done() ? "" : "e:Easy|n:Normal|h:Hard");
        v["message"] = done() ? "The road home is quiet." :
            "A village under siege. One oath to keep.";
        v["detail"] = "Defeat every goblin before your stamina runs out.";
        return v;
    }
    const bool daylight = day();
    const int left = int(world.goblins.size());
    v["mode"] = level.name;
    const int moves = 12 - turn % 12;
    v["period"] = daylight ? "day" : "night";
    v["time"] = string(daylight ? "Day " : "Night ") + to_string(1 + turn / 24);
    v["hour"] = to_string(1 + turn % 12);
    v["change"] = string(daylight ? "Dusk in " : "Dawn in ") + to_string(moves)
        + (moves == 1 ? " move" : " moves");
    v["turn"] = to_string(turn);
    v["remaining"] = to_string(left);
    v["kills"] = to_string(total - left) + "/" + to_string(total);
    v["skill"] = to_string(player.skill);
    v["stamina"] = to_string(player.stamina) + "/" + to_string(player.maxStamina);
    v["luck"] = to_string(player.luck) + "/" + to_string(player.maxLuck);
    v["gear"] = player.gear < 0 ? "Unarmed" : gear[player.gear].name;
    v["message"] = message;
    if (phase == Phase::Map) {
        scene("map", world.tracks(player.pos), "", "n:North|w:West|s:South|e:East");
        v["gridSize"] = to_string(level.dayRadius * 2 + 1);
        v["board"] = world.draw(player.pos, daylight ? level.dayRadius : level.nightRadius);
        v["detail"] = daylight ? "Full sight. Goblins move less often."
                               : "Short sight. Goblins move more often.";
    } else if (phase == Phase::Battle || phase == Phase::Luck) {
        const auto& enemy = world.goblins[target];
        scene("battle", "Goblin  -  Round " + to_string(round), daylight ? goblin : nightGoblin,
              phase == Phase::Battle ? " :Roll dice" : "y:Test luck|n:Accept");
        v["detail"] = "Goblin skill " + to_string(enemy.skill) + "  |  Stamina " + to_string(enemy.stamina);
        if (phase == Phase::Luck) {
            v["rolls"] = rolls;
            v["risk"] = "Spend 1 luck to " + string(dealt ? "deal " : "take ")
                + to_string(luckyDamage(true)) + " damage on success or "
                + to_string(luckyDamage(false)) + " on failure.";
        } else if (!rolls.empty()) {
            v["rolls"] = "Last roll: " + rolls;
        }
    } else if (phase == Phase::Chest) {
        const bool swapping = player.gear >= 0;
        scene("chest", gear[found].name, string(gear[found].art) + "\n" + openChest,
              swapping ? "y:Swap|n:Keep old" : "y:Equip|n:Leave");
        v["closedChest"] = closedChest;
        v["message"] = swapping ? "Replace " + v["gear"] + "?\nYou lose it if you swap."
                                : "Equip this item? Anything left behind is lost.";
        v["detail"] = comparison(player, found);
    } else if (phase == Phase::Trap) {
        scene("trap", "A hidden trap", snare, "y:Test luck|n:Accept");
    } else {
        const bool won = phase == Phase::Won;
        scene(won ? "won" : "lost", won ? "Village saved" : "Game over",
              won ? village : grave, "r:Play again|q:Quit");
        v["detail"] = v["kills"] + " goblins slain in " + v["turn"] + " turns.";
    }
    return v;
}
