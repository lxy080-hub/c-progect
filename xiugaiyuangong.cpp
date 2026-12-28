#include<iostream>
#include"yuangong.h"
#include<string>

using namespace std;
static bool hefaDianhua(const string& zifuchuan) 
{
    if (zifuchuan.size() < 7 || zifuchuan.size() > 12) {
        return false;
    }
    for (size_t i = 0; i < zifuchuan.size(); ++i) {
        if (zifuchuan[i] < '0' || zifuchuan[i] > '9') {
            return false;
        }
    }
    return true;
}
void xiugaiYuangong(YuanGongBiao&biao)
{
if(biao.shuliang==0||biao.tou == NULL)  //shuliang=数量（当前员工人数）
{
cout<<"当前没有员工记录！" <<endl;      //如果表里一个人都没有，就没法改，直接提示后结束
return;
}
 //如果表里有人，就进行下一步输入
 
string xingming;   //输入要改信息的员工的姓名
cout<<"请输入要修改的员工姓名：";
if (!duquZifuchuan(xingming))
{ 
 cout <<endl;
  return; 
}
if (xingming.empty())
{
    cout << "  姓名不能为空。"<<endl;
    return;
}
 YuanGong* p = anzhaoXingming(biao, xingming);//按姓名在链表里找人
 // 找到就返回那个员工的地址，没找到返回 NULL并作出“没找到员工的提示”
 if (p == NULL)    

    {
        cout << "没找到这个员工！" << endl;
        return;
    }

    xianshiTiao(*p); //先把原来的信息找出来，方便对照
    int xuanxiang=0;
    cout<<"请选择要修改的内容（1姓名 2性别 3年龄 4电话 5住址）："; //询问要修改的内容
    duquZhengshu(xuanxiang);
    switch(xuanxiang) //按照输入的数字改对应的信息
    {
   case 1: {
    cout << "请输入新姓名：";
    string xin;
    while (true) {
        if (!duquZifuchuan(xin)) { cout << "\n"; return; }
        if (xin.empty()) {
            cout << "  姓名不能为空，请重新输入。" << endl;
            continue;
        }
        if (xin == p->xingming) break;              // 没改名，直接通过
        if (anzhaoXingming(biao, xin) != NULL) {    // 和别人重名，拒绝
            cout << "  该姓名已存在，请换一个姓名。" << endl;
            continue;
        }
        p->xingming = xin;
        break;
    }
    break;
}
case 2: {
    cout << "请输入新性别：";
    string xin;
    while (true) {
        if (!duquZifuchuan(xin)) { cout << "\n"; return; }
        if (xin == "男" || xin == "女") {
            p->xingbie = xin;
            break;
        }
        cout << "  性别只能填 男 或 女，请重新输入。" << endl;
    }
    break;
}
case 3: {
    cout << "请输入新年龄：";
    int nianling = 0;
    while (true) {
        if (!duquZhengshu(nianling)) {
            if (cin.eof()) { cout << endl; return; }
            cout << "  年龄输入无效，请输入数字。" << endl;
            continue;
        }
        if (nianling < 1 || nianling > 150) {
            cout << "  年龄必须在 1~150 之间，请重新输入。" << endl;
            continue;
        }
        p->nianling = nianling;
        break;
    }
    break;
}
case 4: {
    cout << "请输入新电话：";
    string xin;
    while (true) {
        if (!duquZifuchuan(xin)) { cout << "\n"; return; }
        if (hefaDianhua(xin)) {
            p->dianhua = xin;
            break;
        }
        cout << "  联系电话必须是 7~12 位数字，请重新输入。" << endl;
    }
    break;
}

    case 5:
    {
    cout << "请输入新住址：";
    string xinzhuzhi;
    while (true) {
        if (!duquZifuchuan(xinzhuzhi)) 
        {
          cout << "输入有误，请重新输入"<<endl;
          return;
        }
        if (!xinzhuzhi.empty())
        {
            p->zhuzhi = xinzhuzhi;
            break;
        }
        cout << "  家庭住址不能为空，请重新输入。"<<endl;
    }
    break;
    }
     default:
    cout << "输入有误！" << endl;
    return;

}

 xianshiTiao(*p); //显示改完后的信息，确认修改成功
    cout << "修改成功！" << endl;
}
