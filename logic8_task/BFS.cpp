#define _CRT_SECURE_NO_WARNINGS

#include "BFS.h"
#include "Queue.h"
#include <queue>

// BFS с матрицей и стандартной очередью
vector<int> bfsMatrixQueue(
    const Graph& g,
    int startVertex)
{
    vector<bool> visited(g.n, false);
    vector<int> order;

    queue<int> q;

    // Переводим номер вершины в индекс массива
    int start = startVertex - 1;

    // Сначала обходим компоненту стартовой вершины
    q.push(start);
    visited[start] = true;

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        order.push_back(v);

        for (int i = 0; i < g.n; i++)
        {
            if (g.a[v][i] == 1 && !visited[i])
            {
                q.push(i);
                visited[i] = true;
            }
        }
    }

    // Если граф несвязный, обходим остальные компоненты
    for (int start = 0; start < g.n; start++)
    {
        if (!visited[start])
        {
            q.push(start);
            visited[start] = true;

            while (!q.empty())
            {
                int v = q.front();
                q.pop();

                order.push_back(v);

                for (int i = 0; i < g.n; i++)
                {
                    if (g.a[v][i] == 1 && !visited[i])
                    {
                        q.push(i);
                        visited[i] = true;
                    }
                }
            }
        }
    }

    return order;
}



// BFS со списками смежности
vector<int> bfsListQueue(
    const vector<vector<int>>& list,
    int startVertex)
{
    int n = (int)list.size();

    vector<bool> visited(n, false);
    vector<int> order;

    queue<int> q;

    int start = startVertex - 1;

    q.push(start);
    visited[start] = true;

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        order.push_back(v);

        for (int i : list[v])
        {
            if (!visited[i])
            {
                q.push(i);
                visited[i] = true;
            }
        }
    }

    // Обход остальных компонент графа
    for (int start = 0; start < n; start++)
    {
        if (!visited[start])
        {
            q.push(start);
            visited[start] = true;

            while (!q.empty())
            {
                int v = q.front();
                q.pop();

                order.push_back(v);

                for (int i : list[v])
                {
                    if (!visited[i])
                    {
                        q.push(i);
                        visited[i] = true;
                    }
                }
            }
        }
    }

    return order;
}



// BFS с матрицей и собственной очередью
vector<int> bfsMatrixLinkedQueue(
    const Graph& g,
    int startVertex)
{
    vector<bool> visited(g.n, false);
    vector<int> order;

    LinkedQueue q;

    int start = startVertex - 1;

    q.push(start);
    visited[start] = true;

    while (!q.empty())
    {
        int v = q.pop();

        order.push_back(v);

        for (int i = 0; i < g.n; i++)
        {
            if (g.a[v][i] == 1 && !visited[i])
            {
                q.push(i);
                visited[i] = true;
            }
        }
    }

    // Обход остальных компонент
    for (int start = 0; start < g.n; start++)
    {
        if (!visited[start])
        {
            q.push(start);
            visited[start] = true;

            while (!q.empty())
            {
                int v = q.pop();

                order.push_back(v);

                for (int i = 0; i < g.n; i++)
                {
                    if (g.a[v][i] == 1 && !visited[i])
                    {
                        q.push(i);
                        visited[i] = true;
                    }
                }
            }
        }
    }

    return order;
}



// Вывод порядка обхода
void printOrder(const vector<int>& order)
{
    cout << "\nBFS order:\n";

    for (int v : order)
    {
        cout << v + 1 << " ";
    }

    cout << "\n";
}