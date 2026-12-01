# 日常操作备忘

## 打开项目（唯一正确姿势）

```bash
cd /mnt/c/dev/My-CPP-Journey
code .
```

> ⚠️ 必须带开头的 `/`。写成 `mnt/c/...` 会在家目录下造一个假的同名空目录，
> 症状是 `git status` 报 `fatal: not a git repository`。

判断位置对不对：终端提示符应该是 `/mnt/c/dev/My-CPP-Journey`
而不是 `~/mnt/c/dev/My-CPP-Journey`。

## 编译运行

单文件：

```bash
g++ -std=c++17 -Wall -Wextra 文件名.cpp -o app && ./app
```

多文件（`.h` 不用列）：

```bash
g++ -std=c++17 -Wall -Wextra main.cpp Player.cpp -o app && ./app
```

参数含义：

| 参数 | 作用 |
|---|---|
| `-std=c++17` | 指定 C++ 标准（也可用 `-std=c++23`） |
| `-Wall -Wextra` | 打开所有警告，**必须加** |
| `-o app` | 输出文件名（Linux 不加 `.exe`） |
| `&& ./app` | 编译成功才运行 |

## 提交推送（三条命令）

```bash
git add .
git commit -m "feat: 一句话说清做了什么"
git push
```

commit message 前缀：

| 前缀 | 用途 |
|---|---|
| `feat:` | 新功能（新类、新机制） |
| `fix:` | 修 bug |
| `refactor:` | 重写但行为不变 |
| `docs:` | 只改 README / 注释 |

## 常用检查

```bash
git status          # 哪些文件改动过
git log --oneline   # 提交历史
git diff            # 具体改了什么
```

## 环境信息

| 项 | 值 |
|---|---|
| 编辑器 | VS Code + WSL Remote（Ubuntu） |
| 编译器 | g++ 15.2.0（Linux） |
| 语言标准 | C++17 |
| Git 认证 | SSH 密钥（`~/.ssh/id_ed25519`），免密推送 |
| 仓库路径（Windows） | `C:\dev\My-CPP-Journey` |
| 仓库路径（WSL） | `/mnt/c/dev/My-CPP-Journey` |

## 踩过的坑

### 1. WSL 里没有 git 身份配置

Windows 侧和 WSL 侧是**两套独立的 git**（2.56 和 2.53），配置不互通。
两边都要单独配一次：

```bash
git config --global user.name "Sionoa-nano"
git config --global user.email "3259261389@qq.com"
git config --global core.autocrlf true
```

`core.autocrlf true` 不配的话，另一侧 `git status` 会把所有文件标成已修改（CRLF / LF 差异）。

### 2. git push 卡住不动

WSL 里没有凭据管理器，HTTPS 推送会停下来等你输入密码（而 GitHub 早就禁用密码认证）。
症状是终端卡住、没有任何输出。

解法：改用 SSH 密钥（已完成），远程地址为：

```
git@github.com:Sionoa-nano/My-CPP-Journey.git
```

### 3. Clash 开着时 WSL 连不上 GitHub

症状：`curl https://github.com` 报 `GnuTLS recv error (-110)` 或 `HTTP2 framing layer` 错误。
原因：Clash 的系统代理 / TUN 模式接管了 WSL 的出网流量。

排查顺序：

1. `curl -I https://www.baidu.com` —— 通不通？（判断是整个网络问题还是只有 GitHub）
2. 只有 GitHub 不通 → 关掉 Clash 的 TUN 模式，或关闭系统代理
3. 需要长期共存 → 在 `C:\Users\32592\.wslconfig` 里加：

```ini
[wsl2]
networkingMode=mirrored
autoProxy=true
```

然后 `wsl --shutdown` 重启 WSL。
