# 通讯录管理系统

用 C++ 写的控制台通讯录，支持添加、显示、查找、修改、删除、清空六种操作。
**只用到「结构体 + 数组 + 函数 + 指针传参」**，是黑马 C++ 课程结构体章节的综合案例，在此基础上补了输入校验和边界处理。

## 功能

| 序号 | 功能 | 说明 |
|---|---|---|
| 1 | 添加联系人 | 姓名、性别、年龄、电话、地址；通讯录满 1000 人时拒绝添加 |
| 2 | 显示联系人 | 列出全部联系人；为空时给出提示 |
| 3 | 删除联系人 | 按姓名查找后删除，并把后面的元素整体前移 |
| 4 | 查找联系人 | 按姓名查找并显示详情，找不到时提示 |
| 5 | 修改联系人 | 按姓名查找后重新录入全部字段 |
| 6 | 清空联系人 | 需要二次确认（1 确认 / 2 取消） |
| 0 | 退出系统 | — |

## 编译运行

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o app && ./app
```

Windows 下用 Visual Studio 打开 `main.cpp` 直接编译也可以。

## 数据结构

```cpp
struct person {          // 一个联系人
    string name;
    int    sex;          // 1 男 2 女
    int    age;
    string phone;
    string address;
};

struct addressbook {     // 通讯录本体：定长数组 + 实际人数
    person personArray[MAX_SIZE];
    int    size;
};
```

用**定长数组 + size 计数**的方式管理数据：

- `personArray[0]` 到 `personArray[size-1]` 是有效数据
- `personArray[size]` 往后全是未使用的空间
- 所有遍历都以 `i < size` 为边界，而不是 `i < MAX_SIZE`

## 关键实现

| 功能 | 实现要点 |
|---|---|
| **添加** | 写入下标 `size` 的位置，然后 `size++`。写入前先判断 `size == MAX_SIZE` |
| **删除** | 找到下标 `index` 后，把 `index+1` 到 `size-1` 的元素逐个前移一位，再 `size--`。循环边界必须是 `i < size - 1`，否则会读到未初始化区域 |
| **查找** | 遍历比对 `name`，返回下标；找不到返回 `-1`。删除和修改都复用它 |
| **修改** | 复用查找拿到下标，逐个字段重新赋值 |
| **清空** | 直接把 `size` 置 0，旧数据留在数组里但不再可见 |
| **输入校验** | 统一用 `readInt()` 读整数：读取失败时 `cin.clear()` + `cin.ignore()`，避免死循环 |

## 踩过的坑

### 1. 改了性别却没生效（隐藏依赖）

最初 `inputsex()` 写成这样：

```cpp
void inputsex(addressbook *abs)
{
    abs->personArray[abs->size].sex = sex;   // 依赖外部的 size
}
```

添加时 `size` 恰好等于"新位置"，所以工作正常；但**修改**时 `size` 是人数（比如 2），要改的是下标 0，结果性别被写到了第 3 个位置——一个还不存在的联系人身上。

现象是"修改后性别没变"，但程序不报错、不崩溃，只改错数据。

**修复**：把"写到第几个人"变成显式参数：

```cpp
void inputsex(addressbook *abs, int index)
{
    abs->personArray[index].sex = sex;
}
// 添加时：inputsex(abs, abs->size);
// 修改时：inputsex(abs, index);
```

**教训**：函数不要隐式依赖"外部状态的含义"。`size` 有时是"人数"、有时被当"下一个空位"用，这种双重语义最容易出 bug。

### 2. 输入字母导致死循环刷屏

年龄输入 `abc` 时，`cin >> age` 失败并置上 `failbit`，此后**所有** `cin >>` 都会立即返回、不再等待输入，`while(true)` 里的校验循环就变成了疯狂刷屏。

**修复**：`cin.clear()` 清除错误标志 + `cin.ignore(10000, '\n')` 丢弃这一行残留，两者缺一不可。

- 只 `clear()` 不 `ignore()` → 坏字符还在缓冲区，下次又读到它
- 只 `ignore()` 不 `clear()` → 错误标志还在，下一次读取依然立刻失败

### 3. `#define max 1000` 会炸掉 `std::max`

`#define` 是纯文本替换，写了 `#define max 1000` 之后，任何 `std::max(a, b)` 都会被替换成 `1000(a, b)`，报错信息还极难懂。

**改成**：`const int MAX_SIZE = 1000;`

### 4. 编译产物混进仓库

Linux 下 `g++ main.cpp -o main` 生成的可执行文件没有后缀，`.gitignore` 里的 `*.exe` 挡不住它。

**修复**：在 `.gitignore` 里按路径精确排除：

```
/cpp-basics/addressbook/main
/cpp-basics/addressbook/app
```

## 已知可改进项

- [ ] 按年龄排序显示（复用冒泡排序）
- [ ] 姓名和地址支持空格（现在用 `cin >>` 遇空格会截断，需要 `getline`）
- [ ] 只读函数参数加 `const`（如 `showperson`）
- [ ] 数据持久化到文件（学到文件操作章节后补）
- [ ] 每次操作后清屏，避免菜单刷满屏幕
