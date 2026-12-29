#include "cpusim/simulator.hpp"
#include "cpusim/input_source.hpp"
using namespace std;

void simulator::randomTaskProcess(int n){
    input_source t(n);
    t.taskcopy(this->waiting);
    taskProcess();
}

void simulator::taskProcess(){

    if(!running.empty()){
        task cur=running.front();
        if(cur.finishTime==curTime){
            running.pop_front();
            cout<<"任务id:"<<cur.id<<" 名字:"<<cur.name<<" 优先级:"<<cur.priority<<" 状态:已完成 "<<"消耗时间: "<<cur.dur<<" 当前时间: "<<curTime<<endl;
        } 
        else{
        cout<<"当前时间片正在运行任务:"<<running.front().name<<endl;
        curTime++;
    }
    }
    else{
        if(!waiting.empty()){
        running.push_back(waiting.top());
        running.front().finishTime=curTime+running.front().dur;
        waiting.pop();
        }
    }
}

void simulator::addTaskProcess(task &t){
    waiting.push(t);
}

void simulator::clearTaskProcess(){
    while(!running.empty()||!waiting.empty()){
        taskProcess();
    }
}