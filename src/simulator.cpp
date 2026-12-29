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
            cout<<"任务:"<<cur.id<<" 已完成,消耗时间: "<<cur.dur<<",当前时间:"<<curTime<<endl;
        }
}