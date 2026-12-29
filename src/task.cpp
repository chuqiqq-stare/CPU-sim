#include "cpusim/task.hpp"

task::task(int i,int t,int p):id(i),dur(t),priority(p){}
task::task(int i,int t,int p,string n):id(i),dur(t),priority(p),name(n){}

bool task::operator<(const task& o)const{
        if(priority==o.priority) return id<o.id;
        return priority>o.priority;
    }

