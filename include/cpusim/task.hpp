#pragma once
#include <bits/stdc++.h>
#include <iostream>
using namespace std;

class task{
private:
    int id,dur,priority;
    string name;
public:
    task(int i, int t, int p);
    task(int i, int t, int p,string n);
    bool operator<(const task& o) const;
    friend class simulator;  
};