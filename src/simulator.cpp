#include "cpusim/simulator.hpp"
#include "cpusim/input_source.hpp"
#include <random>
using namespace std;

void simulator::randomTaskProcess(int n){
    random_device rd;
    mt19937 rng(rd());//随机种子
    uniform_int_distribution<int> dist_tim(1,2);    // [1,2]
    input_source t;

    for(int i=0;i<n;i++){
                int OrDer=dist_tim(rng);

                if(OrDer==1){
                task cur=t.getTaskCopy();
                addTaskProcess(cur);
                cout<<"任务已添加"<<endl;
                cout<<"当前时间:"<<curTime<<endl;
                }

                else if(OrDer==2){
                    cout<<"当前时间:"<<curTime<<endl;
                    if(empty()) curTime++;
                }
                taskProcess();
            }
            clearTaskProcess();
            cout<<"任务运行结束"<<endl;  
}

void simulator::taskProcess(){
    if(!running.empty()){
        task cur=running.front();
       
        if(cur.finishTime==curTime){
            running.pop_front();
            cout<<"任务id:"<<cur.id<<" 名字:"<<cur.name<<" 优先级:"<<cur.priority<<" 状态:已完成 "<<"消耗时间: "<<cur.dur<<" 当前时间: "<<curTime<<endl;
        } 
        else{
        curTime++;
        cout<<"当前时间片正在运行任务:"<<running.front().name<<endl;
    }
    }
    else{
        if(!waiting.empty()){
        running.push_back(waiting.top());
        running.front().finishTime=curTime+running.front().dur;
        waiting.pop();
        curTime++;
        }
    }
}

void simulator::addTaskProcess(task &t){
    waiting.push(t);
}

void simulator::clearTaskProcess(){
    while(!running.empty()||!waiting.empty()){
        cout<<"当前时间: "<<curTime<<endl;
        taskProcess();
    }
}

