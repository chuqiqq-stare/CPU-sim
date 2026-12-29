#include <bits/stdc++.h>
#include <iostream>
#include "cpusim/task.hpp"
#include "cpusim/input_source.hpp"
using namespace std;


input_source::input_source(int n){
    
        mt19937 rng(20261128);//固定种子

        uniform_int_distribution<int> dist_tim(1, 20);    // [1,20]
        uniform_int_distribution<int> dist_sig(-20, 19);     // [-20,19]

        for(int i=1;i<=n;i++){
            int TIME=dist_tim(rng);
            int PRO=dist_sig(rng);

            tasks.push_back({i,TIME,PRO});
        }
    }

void input_source::taskcopy(vector<task> &t){
    for(auto tk:tasks){
        t.push_back(tk);
    }
}
        
    
    


