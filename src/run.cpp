#include <bits/stdc++.h>
#include "cpusim/run.hpp"
using namespace std;

void run::CPUrunning(){
    system("chcp 65001 > nul");
    cout<<"CPU开始运行\n";
   
    while(true){
        cout<<"请选择需要的运行方式:\n";
        cout<<"如需要运行指定任务请输入t\n";
        cout<<"需要测试随机任务用例请输入r\n";
        cout<<"需要关闭CPU请输入close\n";
        cout.flush();//单打印后立即刷新输出，并在读取输入失败时退出循环，避免输出滞留或 EOF 时空转。
        string order;
        if (!(cin >> order)) {
            break;
        }
        if(order=="t"){
            
        }
        if(order=="r"){

        }
        if(order=="close") {
            break;
        }
    }
    cout<<"CPU已关闭"<<endl;
}
