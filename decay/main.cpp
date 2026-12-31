#include "Game.h"
#include <chrono>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

namespace {
class Console {
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD previous{};
#else
    termios previous{};
#endif
    bool interactive = false;
public:
    Console() {
#ifdef _WIN32
        interactive = GetConsoleMode(output, &previous) &&
            SetConsoleMode(output, previous | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
        if (tcgetattr(STDIN_FILENO, &previous) == 0) {
            termios raw = previous;
            raw.c_lflag &= ~(ICANON | ECHO);
            interactive = tcsetattr(STDIN_FILENO, TCSANOW, &raw) == 0;
        }
#endif
    }
    ~Console() {
#ifdef _WIN32
        if (interactive) SetConsoleMode(output, previous);
#else
        if (interactive) tcsetattr(STDIN_FILENO, TCSANOW, &previous);
#endif
    }
    int read(bool walking) const {
#ifdef _WIN32
        if (interactive) {
            int k = _getch();
            if (k == 0 || k == 224) {
                int arrow = _getch();
                if (!walking) return 0;
                switch (arrow) {
                case 72: return 'n';
                case 80: return 's';
                case 75: return 'w';
                case 77: return 'e';
                default: return 0;
                }
            }
            return k;
        }
#else
        (void)walking;
#endif
        return std::cin.get();
    }
    void render(View& v) const {
        if (interactive) std::cout << "\033[2J\033[H";
        if (!v["time"].empty()) {
            const bool night = v["period"] == "night";
            if (interactive) std::cout << (night ? "\033[96m" : "\033[93m");
            std::cout << (night ? "( ) " : "[*] ") << v["time"] << " / Hour " << v["hour"]
                      << " / " << v["change"];
            if (interactive) std::cout << "\033[0m";
            std::cout << "    " << v["mode"] << "    Goblins left " << v["remaining"]
                      << "\nSkill " << v["skill"] << "    Stamina " << v["stamina"]
                      << "    Luck " << v["luck"] << "    " << v["gear"] << '\n';
        }
        if (!v["board"].empty()) {
            for (char c : v["board"]) {
                std::cout << c;
                if (c != '\n') std::cout << ' ';
            }
            std::cout << "\nP Hero   @ Goblin   ? Mystery   # Wall\n";
        } else if (!v["art"].empty()) std::cout << v["art"] << '\n';
        if (v["scene"] != "title") std::cout << v["heading"] << '\n';
        for (auto line : {"rolls", "message", "risk", "detail"})
            if (!v[line].empty()) std::cout << v[line] << '\n';
        std::istringstream actions(v["actions"]);
        std::string action;
        while (std::getline(actions, action, '|')) {
            std::cout << '[' << (action[0] == ' ' ? "Enter" : action.substr(0,1))
                      << "] " << action.substr(2) << "  ";
        }
        if (v["scene"] != "help" && v["scene"] != "confirm") {
            std::cout << "[?] Guide";
            if (v["scene"] == "title") std::cout << "  [q] Quit";
            if (v["scene"] == "map") std::cout << "  [r] Restart  [q] Quit";
        }
        std::cout << std::endl;
    }
};
}

int main() {
    Console console;
    Game game(static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count()));
    while (!game.done()) {
        auto view = game.view();
        console.render(view);
        int k = console.read(view["scene"] == "map");
        if (k == EOF) break;
        game.key(k == '\r' || k == '\n' ? ' ' : char(k));
    }
}
