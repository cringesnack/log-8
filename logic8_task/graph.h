#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>

using namespace std;

struct Graph
{   //количество вершин
    int n;
    //указатель на указатели для создания 2мерной структуры
    int** a; 
};

// Создание графа
Graph createGraph(int n);

// Освобождение памяти графа
void freeGraph(Graph& g);

// Генерация случайного графа
void generateGraph(Graph& g,
    int edgeProbability,
    int loopProbability);

// Вывод матрицы смежности
void printGraph(const Graph& g);

// Преобразование матрицы в список смежности 
// (возвращает динамический контейнер, в котором для каждой вершины 
// хранится список её соседей)
vector<vector<int>> matrixToList(const Graph& g);
// Вывод списка смежности
void printAdjacencyList(const vector<vector<int>>& list);

#endif
