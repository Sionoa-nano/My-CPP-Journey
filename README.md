# My-CPP-Journey

记录我从零开始的 C++ / 游戏开发（客户端方向）学习路径。
目标：把每一周的产出都变成可运行、可复现、可讲清楚的代码。

## 目录结构

| 路径 | 内容 |
|---|---|
| `cpp-basics/player/` | 面向对象基础：构造/析构、`const` 成员函数、边界值钳制、死亡判定 |

## 已完成

- [x] **W1 · `Player` 类**
  - 构造函数用初始化列表完成成员初始化
  - `TakeDamage()` 用 `std::max(0, hp - dmg)` 钳制伤害溢出，血量不会变负数
  - `Heal()` 用 `std::min(maxHp, hp + amount)` 防止治疗超过上限
  - `IsDead()`、`PrintStatus()` 声明为 `const`，保证只读函数不修改对象状态

## 环境

| 项 | 版本 / 说明 |
|---|---|
| IDE | Visual Studio Community 2026（工作负载：使用 C++ 的游戏开发） |
| 平台工具集 | v145 |
| C++ 标准 | ISO C++23 |
| 构建方式 | 解决方案 `player.slnx`，`x64 / Debug` |

## 运行

打开 `cpp-basics/player/player.slnx` → **Ctrl+F5**。

预期输出：

```
YG HP: 100/100
YG HP: 70/100
YG HP: 0/100 [DEAD]
YG HP: 50/100
```

## 踩过的坑

- **伤害溢出变成负数**：先写的是 `hp_ -= dmg`，受到 80 点伤害后血量显示 `-10`。改成 `hp_ = std::max(0, hp_ - dmg)` 后正确钳制在 0。
- **治疗溢出超过上限**：同理用 `std::min(maxHp_, hp_ + amount)`，否则治疗会突破血量上限。
- **`PrintStatus()` 缺 `const`**：如果之后要用 `const Player&` 传参，非 `const` 成员函数调用不了，养成只读函数加 `const` 的习惯。
- **GitHub 上传前必须配 `.gitignore`**：VS 会生成 `x64/`、`player/`（中间目录）、`.vs/` 等大量二进制文件，不忽略的话仓库会迅速膨胀到几百 MB。
