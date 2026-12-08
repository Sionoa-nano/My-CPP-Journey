# 通讯录管理系统

用 C++ 写的控制台通讯录，支持添加、显示（三种排序方式）、查找、修改、删除、清空七种操作。
**只用到「结构体 + 数组 + 函数 + 指针传参」**，是黑马 C++ 课程结构体章节的综合案例，在此基础上补了输入校验、边界处理和排序显示。

## 功能

| 序号 | 功能 | 说明 |
|---|---|---|
| 1 | 添加联系人 | 姓名、性别、年龄、电话、地址；通讯录满 1000 人时拒绝添加 |
| 2 | 显示联系人 | 三种方式：按添加时间 / 按年龄从大到小 / 按年龄从小到大 |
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
const int MAX_SIZE = 1000;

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
| **排序显示** | 复制一份数组到 `tmp`，对副本冒泡排序后显示，**原数组不动**（详见下节） |
| **清空** | 直接把 `size` 置 0，旧数据留在数组里但不再可见 |
| **输入校验** | 统一用 `readInt()` 读整数：读取失败时 `cin.clear()` + `cin.ignore()`，避免死循环 |

## 排序设计：不动原数据

`sortAndShow(book, desc)` 的实现分三步：

```cpp
person tmp[MAX_SIZE];                      // ① 复制一份
for (int i = 0; i < book->size; i++)
    tmp[i] = book->personArray[i];

// ② 只对副本冒泡排序
for (int i = 0; i < book->size - 1; i++)
    for (int j = 0; j < book->size - i - 1; j++) {
        bool needSwap = desc ? (tmp[j].age < tmp[j+1].age)
                             : (tmp[j].age > tmp[j+1].age);
        if (needSwap) { /* 交换整条记录 */ }
    }

// ③ 显示副本
```

**为什么不能直接排 `personArray`**：一旦原地排序，"按添加时间显示"就永久失效了——数组里没有任何字段记录"谁先添加的"，原始顺序再也找不回来。

**`desc` 参数同时解决了三个问题**：一个函数支持两个方向（原来写了两个几乎相同的函数）、删掉了没用的中间变量、避免重复代码。

> 工程上更优的做法是**只排下标或指针**（`std::vector<int> idx` + 按 `age` 比较），
> 数据一个字节都不动，排序成本从"复制 1000 个结构体"降到"排 1000 个 int"。
> 学完 STL 后会重构成那样。

## 踩过的坑

### 1. 改了性别却没生效（隐藏依赖）

最初 `inputsex()` 写成这样：

```cpp
void inputsex(addressbook *book)
{
    book->personArray[book->size].sex = sex;   // 依赖外部的 size
}
```

添加时 `size` 恰好等于"新位置"，所以工作正常；但**修改**时 `size` 是人数（比如 2），要改的是下标 0，结果性别被写到了第 3 个位置——一个还不存在的联系人身上。

现象是"修改后性别没变"，但程序不报错、不崩溃，只改错数据。

**修复**：把"写到第几个人"变成显式参数：

```cpp
void inputsex(addressbook *book, int index)
{
    book->personArray[index].sex = sex;
}
// 添加时：inputsex(book, book->size);
// 修改时：inputsex(book, index);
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

### 4. 排序破坏原始顺序

先写的版本是直接对 `personArray` 冒泡排序，结果排完之后"按添加时间显示"就变成了"按年龄显示"——原始顺序丢了。

**修复**：排序只操作副本 `tmp`，原数组不动。

**教训**：**排序的目的是"给你看一个顺序"，不是"把数据改成一个顺序"。** 数据是事实，顺序是视图。

### 5. 编译产物混进仓库

Linux 下 `g++ main.cpp -o main` 生成的可执行文件没有后缀，`.gitignore` 里的 `*.exe` 挡不住它。

**修复**：在 `.gitignore` 里按路径精确排除：

```
/cpp-basics/addressbook/main
/cpp-basics/addressbook/app
```

## 已知可改进项

- [ ] 排序改成"排下标"，避免复制整个结构体
- [ ] 姓名和地址支持空格（现在用 `cin >>` 遇空格会截断，需要 `getline`）
- [ ] 数据持久化到文件（学到文件操作章节后补）
- [ ] 每次操作后清屏，避免菜单刷满屏幕
- [ ] 改造成类版本（`class AddressBook`），学完「类和对象」后重构
