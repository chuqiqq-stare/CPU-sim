#include <bits/stdc++.h>
#include "cpusim/task.hpp"
#include "cpusim/PriorityQueue.hpp"
using namespace std;

inline long long curTime = 0; // 所有翻译单元共享的全局模拟时间

class simulator{
private:
    vector<task> tasks;//任务存储列表，按id
    PriorityQueue running;//运行中队列
public:
    simulator()=default;
    void randomTaskProcess(int n);
    void taskProcess();
    void addTaskProcess(task &t);
};