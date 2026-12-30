#include "task.hpp"
#include "simulator.hpp"
#include  <bits/stdc++.h>
#include <iostream>
using namespace std;

class run:public simulator{
public:
    run()=default;

    void CPUrunning();
};