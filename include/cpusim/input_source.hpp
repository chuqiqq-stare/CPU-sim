#include <bits/stdc++.h>
#include "cpusim/task.hpp"

using namespace std;

class input_source{
private:
    vector<task> tasks;//任务存储表
public:
    input_source(int n);
    void taskcopy(vector<task> &t);//拷贝任务存储

};