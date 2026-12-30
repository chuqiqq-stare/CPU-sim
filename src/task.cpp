#include "cpusim/task.hpp"

int task::nextId = 1;

task::task(int t,int p):id(nextId++),dur(t),priority(p),name("测试用例"+to_string(id)){}
task::task(int t,int p,string n):id(nextId++),dur(t),priority(p),name(n){}

bool task::operator<(const task& o)const{
    if (priority == o.priority) {
        return id < o.id;
    }
    return priority < o.priority;
}

