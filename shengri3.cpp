#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <cstddef>

// ---------- 数据结构 ----------
struct Department {
    std::string deptName;
    std::string deptId;
};

struct Employee {
    std::string empId;
    std::string name;
    int age = 0;
    Department dept;
};

// 部门名 -> 该部门员工在数组中的下标列表
using DeptIndex = std::unordered_map<std::string, std::vector<std::size_t>>;

// ---------- I/O 辅助 ----------
bool readEmployee(std::istream& in, Employee& e) {
    return static_cast<bool>(
        in >> e.empId >> e.name >> e.age
           >> e.dept.deptName >> e.dept.deptId
    );
}

void printEmployee(const Employee& e) {
    std::cout << e.empId  << '\t'
              << e.name   << '\t'
              << e.age    << '\t'
              << e.dept.deptId << '\n';
}

// ---------- 建索引 ----------
DeptIndex buildDeptIndex(const std::vector<Employee>& emps) {
    DeptIndex idx;
    idx.reserve(emps.size());            // 避免 rehash
    for (std::size_t i = 0; i < emps.size(); ++i) {
        idx[emps[i].dept.deptName].push_back(i);
    }
    return idx;
}

// ---------- 查找 + 打印（保留指针接口） ----------
void findEmpByDept(const Employee* empArr, std::size_t n,
                   std::string_view targetDept, const DeptIndex& idx) {
    auto it = idx.find(std::string(targetDept));
    if (it == idx.end() || it->second.empty()) {
        std::cout << "未找到该部门的员工！\n";
        return;
    }
    std::cout << targetDept << "员工列表：\n";
    std::cout << "编号\t姓名\t年龄\t部门编号\n";
    for (std::size_t i : it->second) {
        if (i < n) printEmployee(empArr[i]);   // 防御性边界检查
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n) || n <= 0) return 0;

    std::vector<Employee> emps(n);            // 动态分配 + 自动释放
    for (int i = 0; i < n; ++i) {
        if (!readEmployee(std::cin, emps[i])) {
            std::cerr << "输入数据不完整\n";
            return 1;
        }
    }

    std::string targetDept;
    if (!(std::cin >> targetDept)) {
        std::cerr << "未输入目标部门\n";
        return 1;
    }

    const DeptIndex idx = buildDeptIndex(emps);
    findEmpByDept(emps.data(), emps.size(), targetDept, idx);

    return 0;   // vector 析构时自动释放
}