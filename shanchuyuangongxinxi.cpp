#include "yuangong.h"

#include <iostream>
using namespace std;

// 返回：删除成功返回 true，表中没有该姓名返回 false
int shanchuYuangong(YuanGongBiao& biao, const string& xingming) {
    int shanchushu=0;
    YuanGong* qianqu = nullptr;
    YuanGong* dangqian = biao.tou;  // 从表头开始遍历


    while (dangqian != nullptr ) {
    Yuangong*xiayige=dangqian->xiaiyige;
    }

    if (dangqian ->xingming==xingming) {

    if (qianqu == nullptr) {
        biao.tou = dangqian->xiaiyige;
    } else {
        qianqu->xiaiyige = xiaiyige;
    }

    // 若删除的是尾结点，尾指针需要回退到它的前驱
    if (dangqian == biao.wei) {
        biao.wei = qianqu;
    }

    delete dangqian;  // 释放该员工的全部信息
    --biao.shuliang;
    ++shanchushu;
    }
    else{
        qianqu=dangqian;
    }
    dangqian=xiayige;
    return shanchushu;
}

// 菜单入口：从键盘读取姓名，调用 shanchuYuangong 并输出处理结果
void shanchuYuangongCaidan(YuanGongBiao& biao) {
    cout << "请输入要删除的员工姓名：";
    string xingming;
   if (!getline(cin, xingming))
   {
       return;
   }
qukongge(xingming);
if (xingming.empty()) {
    cout << "姓名不能为空，已取消删除。\n";
    return;
}

    if (shanchuYuangong(biao, xingming)) {
        cout << "删除成功，员工 " << xingming
                  << " 的信息已移除，当前共 " << biao.shuliang << " 人。\n";
    } else {
        cout << "删除失败，未找到姓名为 " << xingming << " 的员工。\n";
    }
}

