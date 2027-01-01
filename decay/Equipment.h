#pragma once
#include <array>

struct Equipment {
    const char* name;
    int skill, stamina, luck;
    const char* art;
};

// Each find sits above the same open chest, centered on column 13.
inline constexpr std::array<Equipment,6> gear{{
    {"Simple Sword", 2, 0, 0, R"(            ^
           /|\
          | | |
          | | |
          | | |
       \__|_|_|__/
        '--[=]--'
           }#{
           (_))"},
    {"Lucky Necklace", 0, 0, 2, R"(       .--o=O=o--.
     o'           'o
     O             O
      o           o
       'o.     .o'
          'o=o'
           /+\
          < * >
           \_/)"},
    {"Axe", 4, -2, 0, R"(      __    _    __
     /  '-.| |.-'  \
    / /  ==[X]==  \ \
    \ \_.-'| |'-._/ /
     \_/   | |   \_/
           | |
           |/|
           |/|
           [_])"},
    {"Bulwark", -2, 15, -2, R"(          __|__
      _.-'  +  '-._
     |o===========o|
     ||   _| |_   ||
     ||  |_   _|  ||
      \\   |_|   //
       \\       //
         '.___.'
            V)"},
    {"Magic Sword", 10, -5, -3, R"(      +     ^     .
           /:\
    .     / * \     +
          |/:\|
      *   | * |   .
     \ '. |/:\| .' /
      '===[<*>]==='
           }#{
        +  <o>  *)"},
    {"Magic Wand", 5, -1, -1, R"(       .    *    +
           /\
     *  --<  >--   .
         \ \/ /
          \o=o/  *
       +   |:|
           |:|    .
           |/|
           (_))"}
}};
