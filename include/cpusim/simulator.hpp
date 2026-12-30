#include <bits/stdc++.h>
#include "cpusim/task.hpp"
#include "cpusim/PriorityQueue.hpp"
using namespace std;

inline long long curTime = 0; // 所有翻译单元共享的全局模拟时间

class simulator{
private:
    PriorityQueue waiting;//任务就绪存储列，按id
    list<task> running;//运行中队列
    int p=0;//指向任务压入顺序的游标
public:
    simulator()=default;
    void randomTaskProcess(int n);
    void taskProcess();
    void addTaskProcess(task &t);
    void clearTaskProcess();
    bool empty(){return running.empty()&&waiting.empty();}
    friend class run;
};