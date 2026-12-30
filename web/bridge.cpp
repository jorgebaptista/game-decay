#include "Game.h"
#include <emscripten.h>
#include <optional>

namespace {
std::optional<Game> game;

void display() {
    EM_ASM({ Module.frame = {}; });
    for (const auto& entry : game->view()) {
        EM_ASM({
            Module.frame[UTF8ToString($0)] = UTF8ToString($1);
        }, entry.first.c_str(), entry.second.c_str());
    }
    EM_ASM({ Module.display(Module.frame); });
}
}

extern "C" {
EMSCRIPTEN_KEEPALIVE void beginGame(unsigned seed) {
    game.emplace(seed);
    display();
}
EMSCRIPTEN_KEEPALIVE void press(int key) {
    game->key(char(key));
    display();
}
}
