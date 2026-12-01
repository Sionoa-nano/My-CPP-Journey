#pragma once
#pragma once
#include <string>

class Player {
public:
    Player(const std::string& name, int hp);
    void TakeDamage(int dmg);
    void Heal(int amount);
    bool IsDead() const;
    void PrintStatus() const;

private:
    std::string name_;
    int hp_;
    int maxHp_;
};