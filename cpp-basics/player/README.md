# Player 类示例（预习样品）

> ⚠️ 这是学到「类和对象」**之前**抄写的示例代码，用于验证工具链。
> 当前阶段不需要完全理解，等学到第 ⑨ 章后回来重写。

## 目的

1. 验证 VS 2026 / g++ 能编译、能调试、能输出
2. 验证 `.gitignore` 能挡住 `x64/`、`.vs/`、`*.obj` 这类编译产物
3. 留一份"课前"的代码，学完面向对象后重写，用 `git diff` 对比自己的进步

## 文件

| 文件 | 内容 |
|---|---|
| `Player.h` | 类声明：成员变量与成员函数 |
| `Player.cpp` | 类实现：构造函数、受伤、治疗、状态打印 |
| `main.cpp` | 测试：造一个角色，打掉血、治疗，观察输出 |
| `player.slnx` | Visual Studio 解决方案（Windows 侧使用） |

## 编译运行

**Windows（Visual Studio）**：打开 `player.slnx`，按 `Ctrl+F5`。

**WSL / Linux（g++）**：

```bash
g++ -std=c++17 -Wall -Wextra main.cpp Player.cpp -o player && ./player
```

## 预期输出

```
YG HP: 100/100
YG HP: 70/100
YG HP: 0/100 [DEAD]
YG HP: 50/100
```

## 代码里用到的四个知识点（等学到再看）

| 知识点 | 位置 | 说明 |
|---|---|---|
| 初始化列表 | `Player::Player(...) : name_(...), hp_(...), maxHp_(...)` | 成员在"出生时"就带值，而不是先构造再赋值 |
| `const` 成员函数 | `bool IsDead() const` | 只读函数，可被 `const` 对象调用 |
| 伤害钳制 | `hp_ = std::max(0, hp_ - dmg)` | 防止血量变负数 |
| 治疗钳制 | `hp_ = std::min(maxHp_, hp_ + amount)` | 防止治疗超过上限 |
2026.12.1
## 测试
这是我在学习 Git 的提交流程。
