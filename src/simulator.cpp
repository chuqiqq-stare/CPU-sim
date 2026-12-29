#include "cpusim/simulator.hpp"
#include "cpusim/input_source.hpp"
using namespace std;

void simulator::randomTaskProcess(int n){
    input_source t(n);
    t.taskcopy(this->tasks);
    taskProcess();
}

void simulator::taskProcess(){
      for(auto t:tasks){
            running.push(t);
        }
        while(!running.empty()){
            task cur=running.top();
            running.pop();
            curTime+=cur.dur;
            cout<<"任务id:"<<cur.id<<" 名字:"<<cur.name<<" 优先级:"<<cur.priority<<" 状态:已完成,消耗时间:"<<cur.dur<<",当前时间:"<<curTime<<endl;
        }
}

void simulator::addTaskProcess(task &t){
    tasks.push_back(t);
}