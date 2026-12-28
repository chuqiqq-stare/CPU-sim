#pragma once
#include <bits/stdc++.h>
#include <iostream>
using namespace std;

class task{
private:
    int id,dur,priority;
    int finish=-1;
public:
    task(int i, int t, int p);
    bool operator<(const task& o) const;
    friend class simulator;  
};