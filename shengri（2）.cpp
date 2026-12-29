#include <iostream>
#include <string>
#include <memory>
using namespace std;

// 部门结构体
struct Department {
    string deptName;   // 部门名称
    string deptId;     // 部门编号
};

// 员工结构体（嵌套部门）
struct Employee {
    string empId;      // 员工编号
    string name;       // 姓名
    int age = 0;       // 年龄
    Department dept;   // 嵌套部门结构体
};

// 查找并打印指定部门的所有员工
void findEmpByDept(const Employee* empArr, int n, const char* targetDept) {
    bool found = false;
    bool headerPrinted = false;

    for (int i = 0; i < n; ++i) {
        if (empArr[i].dept.deptName == targetDept) {
            // 第一次命中时再输出表头，避免空表头
            if (!headerPrinted) {
                cout << targetDept << "员工列表：\n";
                cout << "编号\t姓名\t年龄\t部门编号\n";
                headerPrinted = true;
            }
            const Employee& e = empArr[i];
            cout << e.empId << '\t'
                 << e.name  << '\t'
                 << e.age   << '\t'
                 << e.dept.deptId << '\n';
            found = true;
        }
    }

    if (!found) {
        cout << "未找到该部门的员工！\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 0;
    if (!(cin >> n) || n <= 0) {
        return 0;
    }

    // 动态创建数组 + 智能指针自动释放
    auto empArr = make_unique<Employee[]>(n);

    for (int i = 0; i < n; ++i) {
        cin >> empArr[i].empId
            >> empArr[i].name
            >> empArr[i].age
            >> empArr[i].dept.deptName
            >> empArr[i].dept.deptId;
    }

    string targetDept;
    cin >> targetDept;

    findEmpByDept(empArr.get(), n, targetDept.c_str());

    // 无需手动 delete[]，unique_ptr 自动释放
    return 0;
}