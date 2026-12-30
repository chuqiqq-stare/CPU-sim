#include <bits/stdc++.h>
#include <iostream>
#include <random>
#include "cpusim/task.hpp"
#include "cpusim/input_source.hpp"
using namespace std;

task input_source::getTaskCopy(){
    random_device rd;
    mt19937 rng(rd());

    uniform_int_distribution<int> dist_dur(1,100);
    uniform_int_distribution<int> dist_pri(-20,19);

    int DUR=dist_dur(rng);
    int PRI=dist_pri(rng);

    task t(DUR,PRI);
    return t;
}
        
    
    


