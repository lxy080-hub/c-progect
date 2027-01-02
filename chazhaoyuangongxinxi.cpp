//查找员工信息
#include "yuangong.h"
#include <iostream>
using namespace std;
// 按姓名查找员工并打印其全部信息
// 参数：biao     -- 员工表
//       xingming -- 待查找员工的姓名
// 打印所有同名员工，返回找到的条数
YuanGong* anzhaoXingming(const YuanGongBiao& biao, const string& xingming) {
    YuanGong* zhaodao = biao.tou;
    while (zhaodao != nullptr) {
        if (zhaodao->xingming == xingming) {
            return zhaodao;
        }
        zhaodao = zhaodao->xiayige;
    }
    return nullptr;
}

void qukongge(string&zifuchuan)
{
    const string kong= "\t\r\n" ;
    size_t yi=
    zifuchuan.find_first_not_of(kong);//yi=第一个非空字符的下标
    if(yi==string::npos){
        zifuchuan.clear();
        return;
    }
    zifuchuan=zifuchuan.substr(yi,zifuchuan.find_last_not_of(kong)-yi+1);
}

int  chazhaoYuangong( const YuanGongBiao& biao,  string& xingming) {
    YuanGong* zhaodao = anzhaoXingming(biao, xingming);

int zhaodaoshu=0;
while (zhaodao != nullptr) {
if(zhaodao->xingming==xingming)
{
    cout << "姓名：" << zhaodao->xingming << '\n'
              << "性别：" << zhaodao->xingbie << '\n'
              << "年龄：" << zhaodao->nianling << '\n'
              << "电话：" << zhaodao->dianhua << '\n'
              << "住址：" << zhaodao->zhuzhi << '\n';
++zhaodaoshu;
}
zhaodao=zhaodao->xiayige;
}
if (zhaodaoshu == 0) cout << "未找到姓名为 " << xingming << " 的员工。\n";
    else cout << "共找到 " << zhaodaoshu << " 条记录。\n";

    return zhaodaoshu ;
}

void chazhaoYuangongCaidan( YuanGongBiao& biao) {
    cout << "请输入要查找的员工姓名：";
    string xingming;
    if (!getline(cin,xingming))
    {
        return;

    }
    qukongge(xingming);
if(xingming.empty())
{
    cout<<"姓名不能为空，已取消查找。\n";
    return;
}
    chazhaoYuangong(biao, xingming);
}

