#include <iostream>
#include <string>
using namespace std;
const int MAX_SIZE = 1000; // 最大人数
// 设计联系人结构体
struct person
{
    string name;
    int sex; // 1 男 2 女
    int age;
    string phone;
    string address;
};
// 设计通讯录结构体
struct addressbook
{
    person personArray[MAX_SIZE];
    int size; // 记录当前通讯录中人数
};
// 读一个整数：输错就提示重输，绝不会进入死循环
int readInt(const string &prompt)
{
    int value;
    while (true)
    {
        cout << prompt;   // 显示的是提示信息
        if (cin >> value) // 读成功
        {
            return value;
        }
        cin.clear();             // 清掉"失败"标志
        cin.ignore(10000, '\n'); // 丢掉这一行剩下的垃圾
        cout << "输入无效，请输入数字" << endl;
    }
}
// 输入性别（index 指定写到第几个人：添加时传 size，修改时传找到的下标）
void inputsex(addressbook *book, int index)
{
    while (true)
    {
        int sex = readInt("请输入性别(1 男 2 女):");
        if (sex == 1 || sex == 2)
        {
            book->personArray[index].sex = sex;
            break;
        }
        else
        {
            cout << "输入无效,请输入1或2" << endl;
        }
    }
}
// 按年龄排序显示（desc = true 从大到小，false 从小到大）
void sortAndShow(addressbook *book, bool desc)
{
    // 1. 复制一份，原数组不动
    person tmp[MAX_SIZE];
    for (int i = 0; i < book->size; i++)
    {
        tmp[i] = book->personArray[i];
    }

    // 2. 对副本冒泡排序
    for (int i = 0; i < book->size - 1; i++)
    {
        for (int j = 0; j < book->size - i - 1; j++)
        {
            bool needSwap = desc ? (tmp[j].age < tmp[j + 1].age)
                                 : (tmp[j].age > tmp[j + 1].age);
            if (needSwap)
            {
                person temp = tmp[j];
                tmp[j] = tmp[j + 1];
                tmp[j + 1] = temp;
            }
        }
    }

    // 3. 显示副本
    for (int i = 0; i < book->size; i++)
    {
        cout << "姓名：" << tmp[i].name << "\t";
        cout << "性别：" << (tmp[i].sex == 1 ? "男" : "女") << "\t";
        cout << "年龄：" << tmp[i].age << "\t";
        cout << "电话：" << tmp[i].phone << "\t";
        cout << "地址：" << tmp[i].address << endl;
        cout << "------------------------" << endl;
    }
}
// 按添加时间显示联系人
void timeshow(addressbook *book)
{
    cout << "联系人信息：" << endl;
    for (int i = 0; i < book->size; i++)
    {
        cout << "姓名：" << book->personArray[i].name << "\t";
        cout << "性别：" << (book->personArray[i].sex == 1 ? "男" : "女") << "\t";
            cout << "年龄：" << book->personArray[i].age << "\t";
            cout << "电话：" << book->personArray[i].phone << "\t";
            cout << "地址：" << book->personArray[i].address << endl;
            cout << "------------------------" << endl;
        }
    }
// 添加联系人
void addperson(addressbook *book)
{
    // 判断通讯录是否已满
    if (book->size == MAX_SIZE)
    {
        cout << "通讯录已满，无法添加联系人" << endl;
        return;
    }
    else
    {
        // 添加联系人
        cout << "请输入姓名：" << endl;
        cin >> book->personArray[book->size].name;
        inputsex(book, book->size); // 添加：写到"当前人数"这个位置（即末尾）
        cout << "请输入年龄：" << endl;
        book->personArray[book->size].age = readInt("请输入年龄:");
        cout << "请输入电话：" << endl;
        cin >> book->personArray[book->size].phone;
        cout << "请输入地址：" << endl;
        cin >> book->personArray[book->size].address;
        book->size++;
        cout << "添加成功" << endl;
    }
}
// 显示联系人
void showperson(addressbook *book)
{
    if (book->size == 0)
    {
        cout << "通讯录为空" << endl;
    }
    else
    {
        cout << "请选择显示方式：" << endl;
        cout << "1. 按添加时间显示" << endl;
        cout << "2. 按年龄从大到小显示" << endl;
        cout << "3. 按年龄从小到大显示" << endl;
        int choice = readInt("请输入您的选择：");
        switch (choice)
        {
        case 1:
            timeshow(book);
            break;
        case 2:
            sortAndShow(book, true);
            break;
        case 3:
            sortAndShow(book, false);
            break;
        default:
            cout << "无效的选择，请重新输入" << endl;
            break;
        }
    }
}
// 检查联系人是否存在
int checkperson(const addressbook *book, const string name)
{
    for (int i = 0; i < book->size; i++)
    {
        if (book->personArray[i].name == name)
        {
            return i;
        }
    }
    return -1;
}
// 删除联系人
void deleteperson(addressbook *book)
{
    string name;
    cout << "请输入要删除的联系人姓名：" << endl;
    cin >> name;
    int index = checkperson(book, name); // book已经是指针了，所以不需要再取地址符号
    if (index == -1)
    {
        cout << "未找到该联系人" << endl;
    }
    else
    {
        for (int i = index; i < book->size - 1; i++)
        {
            book->personArray[i] = book->personArray[i + 1];
        }
        book->size--;
        cout << "删除成功" << endl;
    }
}
// 查找联系人
void findperson(const addressbook *book)
{
    string name;
    cout << "请输入要查找的联系人姓名：" << endl;
    cin >> name;
    int index = checkperson(book, name);
    if (index == -1)
    {
        cout << "未找到该联系人" << endl;
    }
    else
    {
        cout << "找到联系人：" << endl;
        cout << "姓名：" << book->personArray[index].name << "\t";
        cout << "性别：" << (book->personArray[index].sex == 1 ? "男" : "女") << "\t";
        cout << "年龄：" << book->personArray[index].age << "\t";
        cout << "电话：" << book->personArray[index].phone << "\t";
        cout << "地址：" << book->personArray[index].address << endl;
    }
}
// 修改联系人
void modifyperson(addressbook *book)
{
    string name;
    cout << "请输入要修改的联系人姓名：" << endl;
    cin >> name;
    int index = checkperson(book, name);
    if (index == -1)
    {
        cout << "未找到该联系人" << endl;
    }
    else
    {
        cout << "请输入新的姓名：" << endl;
        cin >> book->personArray[index].name;
        inputsex(book, index); // 修改：写到找到的那个下标
        cout << "请输入新的年龄：" << endl;
        book->personArray[index].age = readInt("请输入新的年龄:");
        cout << "请输入新的电话：" << endl;
        cin >> book->personArray[index].phone;
        cout << "请输入新的地址：" << endl;
        cin >> book->personArray[index].address;
        cout << "修改成功" << endl;
    }
}
// 清空联系人
void clearperson(addressbook *book)
{
    cout << "确认清空所有联系人吗？(1 确认 2 取消):" << endl;
    int choice = readInt("请输入您的选择：");
    if (choice == 1)
    {
        book->size = 0;
        cout << "已清空所有联系人" << endl;
    }
    else
    {
        cout << "取消清空联系人" << endl;
    }
}
// 菜单界面
void showMenu()
{
    cout << "=== 通讯录管理系统 ===" << endl;
    cout << "1. 添加联系人" << endl;
    cout << "2. 显示联系人" << endl;
    cout << "3. 删除联系人" << endl;
    cout << "4. 查找联系人" << endl;
    cout << "5. 修改联系人" << endl;
    cout << "6. 清空联系人" << endl;
    cout << "0. 退出系统" << endl;
}

int main()
{
    // 创建通讯录结构体变量
    addressbook book;
    // 初始化通讯录人数
    book.size = 0;
    int choice = 0;
    while (true)
    {
        // 显示菜单
        showMenu();
        choice = readInt("请输入您的选择：");
        switch (choice)
        {
        case 1:
            cout << "添加联系人" << endl;
            addperson(&book);
            break;
        case 2:
            cout << "显示联系人" << endl;
            showperson(&book);
            break;
        case 3:
            cout << "删除联系人" << endl;
            deleteperson(&book);
            break;
        case 4:
            cout << "查找联系人" << endl;
            findperson(&book);
            break;
        case 5:
            cout << "修改联系人" << endl;
            modifyperson(&book);
            break;
        case 6:
            cout << "清空联系人" << endl;
            clearperson(&book);
            break;
        case 0:
            cout << "欢迎下次使用" << endl;
            return 0;
        default:
            cout << "无效的选择，请重新输入" << endl;
            break;
        }
    }
}
