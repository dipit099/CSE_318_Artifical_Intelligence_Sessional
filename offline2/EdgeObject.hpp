#ifndef EDGEOBJECT_HPP
#define EDGEOBJECT_HPP

#include <bits/stdc++.h>
using namespace std;
class EdgeObject
{
public:
    int initial, end, weight;
    EdgeObject(int initial, int end, int weight)
    {
        this->initial = initial;
        this->end = end;
        this->weight = weight;
    }
};
#endif