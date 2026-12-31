#include "Player.h"
#include "Equipment.h"
#include <algorithm>

void Player::equip(int index) {
    if (gear >= 0) {
        skill -= ::gear[gear].skill;
        maxStamina -= ::gear[gear].stamina;
        maxLuck -= ::gear[gear].luck;
    }
    gear = index;
    const auto& bonus = ::gear[index];
    skill += bonus.skill;
    maxStamina += bonus.stamina;
    maxLuck += bonus.luck;
    recover(std::max(0, bonus.stamina));
    luck = std::min(maxLuck, luck + std::max(0, bonus.luck));
}

void Player::recover(int amount) {
    stamina = std::min(maxStamina, stamina + amount);
}
