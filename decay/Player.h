#pragma once
#include "World.h"

/// One active piece of equipment modifies the hero's base statistics.
struct Player {
    Point pos{1,1};
    int skill = 0, stamina = 0, maxStamina = 0, luck = 0, maxLuck = 0;
    int gear = -1;
    void equip(int index);
    void recover(int amount);
};
