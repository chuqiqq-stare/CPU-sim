#include <bits/stdc++.h>
#include "cpusim/run.hpp"

using namespace std;

void run::CPUrunning(){
    system("chcp 65001 > nul");
    cout<<"CPU开始运行\n";
   
    while(true){
        cout<<"请选择当前时间片需要的运行方式:\n";
        cout<<"如需要运行指定任务请输入t\n";
        cout<<"需要测试随机任务用例请输入r\n";
        cout<<"需要关闭CPU请输入close\n";
        cout.flush();//单打印后立即刷新输出，并在读取输入失败时退出循环，避免输出滞留或 EOF 时空转。
        string order;
        if (!(cin >> order)) {
            break;
        }
        simulator cpuSim;
        if(order=="t"){
            while(true){
                cout<<"请选择指令:"<<endl;
                cout<<"输入1:增加长度n的工作的名字和优先级p"<<endl;
                cout<<"输入2:这个时间片没有新的工作"<<endl;
                int OrDer;
                if(!(cin>>OrDer)){
                    break;
                }
                if(OrDer==1){
                    
                    int n,p;
                    string name;
                    cout<<"请输入长度n:"<<endl;
                    cin>>n;
                    cout<<"请输入工作名字:"<<endl;
                    cin>>name;
                    cout<<"请输入优先级p:"<<endl;
                    cin>>p;
                    task cur(n,p,name);
                    cpuSim.addTaskProcess(cur);
                    cout<<"任务已添加"<<endl;
                }
                if(OrDer==2){
                    break;
                }
            }
            cout<<"任务开始运行"<<endl;
            cpuSim.taskProcess();
        }
        else if(order=="r"){
            cout<<"请输入需要测试的数量级:n"<<endl;
            int n;
            if(!(cin>>n)){
                break;
            }
            cpuSim.randomTaskProcess(n);
        }
        else if(order=="close") {
            break;
        }
        else{
            cout<<"非法输入!"<<endl;
        }
    }
    cout<<"CPU已关闭"<<endl;
}
