#include "cpusim/task.hpp"

task::task(int i,int t,int p):id(i),dur(t),priority(p){}

bool task::operator<(const task& o)const{
        if(priority==o.priority) return id<o.id;
        return priority>o.priority;
    }

