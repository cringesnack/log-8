#ifndef BFS_H
#define BFS_H

#include "Graph.h"
#include <vector>

using namespace std;

vector<int> bfsMatrixQueue(
    const Graph& g,
    int startVertex);

vector<int> bfsListQueue(
    const vector<vector<int>>& list,
    int startVertex);

vector<int> bfsMatrixLinkedQueue(
    const Graph& g,
    int startVertex);

void printOrder(const vector<int>& order);

#endif