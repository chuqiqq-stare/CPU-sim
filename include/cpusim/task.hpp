#pragma once
#include <bits/stdc++.h>
#include <iostream>
using namespace std;

class task{
private:
    static int nextId;
    int id;
    int dur,priority;
    int finishTime;
    string name;
public:
    task(int t, int p);
    task(int t, int p,string n);
    bool operator<(const task& o) const;
    friend class simulator;  
};