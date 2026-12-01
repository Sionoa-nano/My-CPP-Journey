#include "Player.h"

int main() {
    Player p("YG", 100);
    p.PrintStatus();
    p.TakeDamage(30);
    p.PrintStatus();
    p.TakeDamage(80);   // 溢出伤害，看会不会变成负数
    p.PrintStatus();
    p.Heal(50);         // 治疗溢出，看会不会超过上限
    p.PrintStatus();
    return 0;
}