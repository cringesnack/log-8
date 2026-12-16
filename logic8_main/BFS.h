#ifndef BFS_H
#define BFS_H

#include "Graph.h"
#include <vector>

using namespace std;

vector<int> bfsMatrixQueue(const Graph& g);

vector<int> bfsListQueue(
    const vector<vector<int>>& list);

vector<int> bfsMatrixLinkedQueue(const Graph& g);

void printOrder(const vector<int>& order);

#endif
