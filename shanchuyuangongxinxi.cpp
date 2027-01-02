#include "yuangong.h"
#include <string>
#include <iostream>
using namespace std;

void qukongge(string& zifuchuan);

//返回删除条数
int shanchuYuangong(YuanGongBiao& biao, const string& xingming) {
    int shanchushu=0;
    YuanGong* qianqu = nullptr;
    YuanGong* dangqian = biao.tou;  // 从表头开始遍历


    while (dangqian != nullptr ) {
    YuanGong*xiayige=dangqian->xiayige;


    if (dangqian ->xingming==xingming) {

    if (qianqu == nullptr) {
        biao.tou = dangqian->xiayige;
    } else {
        qianqu->xiayige = xiayige;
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
    }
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
void qukongge(string&zifuchuan)
{
    const string kong="\t\r\n";
    size_t yi=
    zifuchuan.find_first_not_of(kong);//yi=第一个非空字符的下标
    if(yi==string::npos){
        zifuchuan.clear();
        return;
    }
    zifuchuan=zifuchuan.substr(yi,zifuchuan.find_last_not_of(kong)-yi+1);
}

