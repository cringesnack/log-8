#define _CRT_SECURE_NO_WARNINGS

#include "Graph.h"
#include <cstdlib>
#include <ctime>

// Создание графа
Graph createGraph(int n)
{
    Graph g;

    g.n = n;
    //массив указателей на строки матрицы
    g.a = new int* [n];
    //
    for (int i = 0; i < n; i++)
    {
        g.a[i] = new int[n];

        for (int j = 0; j < n; j++)
        {
            g.a[i][j] = 0;
        }
    }

    return g;
}

// Освобождение памяти
void freeGraph(Graph& g)
{
    for (int i = 0; i < g.n; i++)
    {
        delete[] g.a[i];
    }

    delete[] g.a;

    g.a = nullptr;
    g.n = 0;
}

// Генерация случайного графа
void generateGraph(Graph& g,
    int edgeProbability,
    int loopProbability)
{
    // обычные рёбра
    for (int i = 0; i < g.n; i++)
    {
        for (int j = i + 1; j < g.n; j++)
        {
            int r = rand() % 100;

            if (r < edgeProbability)
            {
                g.a[i][j] = 1;
                g.a[j][i] = 1;
            }
        }
    }

    // петли
    for (int i = 0; i < g.n; i++)
    {
        int r = rand() % 100;

        if (r < loopProbability)
        {
            g.a[i][i] = 1;
        }
    }
}

// Вывод матрицы смежности
void printGraph(const Graph& g)
{
    cout << "\nAdjacency matrix:\n\n";

    cout << "    ";

    for (int j = 0; j < g.n; j++)
    {
        cout << j + 1 << " ";
    }

    cout << "\n";

    for (int i = 0; i < g.n; i++)
    {
        cout << i + 1 << "   ";

        for (int j = 0; j < g.n; j++)
        {
            cout << g.a[i][j] << " ";
        }

        cout << "\n";
    }
}

// Преобразование матрицы в список смежности
vector<vector<int>> matrixToList(const Graph& g)
{
    vector<vector<int>> list(g.n);

    for (int i = 0; i < g.n; i++)
    {
        for (int j = 0; j < g.n; j++)
        {
            if (g.a[i][j] == 1)
            {   //push_back - добавляет в конец vector
                list[i].push_back(j);
            }
        }
    }

    return list;
}

// Вывод списка смежности
void printAdjacencyList(const vector<vector<int>>& list)
{
    cout << "\nAdjacency list:\n\n";

    for (int i = 0; i < (int)list.size(); i++)
    {
        cout << i + 1 << " -> ";

        for (int j : list[i])
        {
            cout << j + 1 << " ";
        }

        cout << "\n";
    }
}