#include "Player.h"
#include <iostream>
#include <algorithm>

Player::Player(const std::string& name, int hp)
    : name_(name), hp_(hp), maxHp_(hp) {
}

void Player::TakeDamage(int dmg) {
    hp_ = std::max(0, hp_ - dmg);
}

void Player::Heal(int amount) {
    hp_ = std::min(maxHp_, hp_ + amount);
}

bool Player::IsDead() const {
    return hp_ <= 0;
}

void Player::PrintStatus() const {
    std::cout << name_ << " HP: " << hp_ << "/" << maxHp_
        << (IsDead() ? " [DEAD]" : "") << std::endl;
}