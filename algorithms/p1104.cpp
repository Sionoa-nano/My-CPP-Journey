#include <iostream>
#include <string>
using namespace std;
struct student
{
    string s;
    int y, m, d;
    int id;
};
int main()
{
    student stu[105];
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> stu[i].s >> stu[i].y >> stu[i].m >> stu[i].d;
        stu[i].id = i;
    }
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if ((stu[j].y > stu[j + 1].y) ||
                (stu[j].y == stu[j + 1].y && stu[j].m > stu[j + 1].m) ||
                (stu[j].y == stu[j + 1].y && stu[j].m == stu[j + 1].m && stu[j].d > stu[j + 1].d) ||
                (stu[j].y == stu[j + 1].y && stu[j].m == stu[j + 1].m && stu[j].d == stu[j + 1].d && stu[j].id < stu[j + 1].id))
            {
                student temp = stu[j];
                stu[j] = stu[j + 1];
                stu[j + 1] = temp;
            }
        }
    }
    for (int i = 0; i < n; i++)
    {
        cout << stu[i].s << "\n";
    }
    return 0;
}