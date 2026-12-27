#include <iostream>
#include <cstring>
using namespace std;

// 定义部门结构体
typedef struct {
    char deptName[30]; // 部门名称
    char deptId[10];   // 部门编号
} Department;

// 定义员工结构体
typedef struct {
    char empId[15];    // 员工编号
    char name[20];     // 姓名
    int age;           // 年龄
    Department dept;   // 嵌套部门结构体
} Employee;

// 查找指定部门的所有员工
void findEmpByDept(Employee* empArr, int n, char* targetDept) {
    bool found = false;

    // 先判断是否存在该部门员工
    for (int i = 0; i < n; i++) {
        if (strcmp(empArr[i].dept.deptName, targetDept) == 0) {
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "未找到该部门的员工！\n";
        return;
    }

    cout << targetDept << "员工列表：\n";
    cout << "编号\t姓名\t年龄\t部门编号\n";

    for (int i = 0; i < n; i++) {
        if (strcmp(empArr[i].dept.deptName, targetDept) == 0) {
            cout << empArr[i].empId << "\t"
                 << empArr[i].name << "\t"
                 << empArr[i].age << "\t"
                 << empArr[i].dept.deptId << "\n";
        }
    }
}

int main() {
    int n;
    cin >> n;

    // 动态创建员工数组
    Employee* empArr = new Employee[n];

    // 录入员工信息
    for (int i = 0; i < n; i++) {
        cin >> empArr[i].empId
            >> empArr[i].name
            >> empArr[i].age
            >> empArr[i].dept.deptName
            >> empArr[i].dept.deptId;
    }

    char targetDept[30];
    cin >> targetDept;

    // 调用查找函数
    findEmpByDept(empArr, n, targetDept);

    // 释放动态内存
    delete[] empArr;

    return 0;
}