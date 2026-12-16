#define _CRT_SECURE_NO_WARNINGS

#include "BFS.h"
#include "Queue.h"
#include <queue>

// BFS с матрицей и стандартной очередью
vector<int> bfsMatrixQueue(const Graph& g)
{   //Массив посещённых вершин
    vector<bool> visited(g.n, false);
    //порядок обхода
    vector<int> order;
    //номера вершин, которые необходимо обработать
    queue<int> q;

    for (int start = 0; start < g.n; start++)
    {
        //Если текущая вершина ещё не посещена, 
        // из неё запускается новый обход
        if (!visited[start])
        {
            //Начальная вершина добавляется в очередь и 
            //сразу отмечается посещённой
            q.push(start);
            visited[start] = true;

            while (!q.empty())
            {
                //Из очереди извлекается первый элемент
                int v = q.front();
                q.pop();
                //Текущая вершина добавляется в результат обхода
                order.push_back(v);
                //Поиск соседей
                for (int i = 0; i < g.n; i++)
                {
                    //1 Между текущей вершиной v и вершиной i существует ребро
                     //2 Вершина i ещё не посещена
                    if (g.a[v][i] == 1 &&
                        !visited[i])
                    {
                        //сосед добавляется в очередь и отмечается посещённым
                        q.push(i);
                        visited[i] = true;
                    }
                }
            }
        }
    }
    //последовательность посещения
    return order;
}



// BFS со списками смежности
vector<int> bfsListQueue(
    const vector<vector<int>>& list)
{
    int n = (int)list.size();
    //массив посещённых вершин
    vector<bool> visited(n, false);
    //массив результата
    vector<int> order;
    //стандартная очередь
    queue<int> q;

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
                //перебирает только соседей текущей вершины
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
vector<int> bfsMatrixLinkedQueue(const Graph& g)
{
    vector<bool> visited(g.n, false);
    vector<int> order;

    LinkedQueue q;

    for (int start = 0; start < g.n; start++)
    {
        if (!visited[start])
        {
            q.push(start);
            visited[start] = true;

            while (!q.empty())
            {
                //Извлекается первый элемент собственной очереди
                int v = q.pop();

                order.push_back(v);

                for (int i = 0; i < g.n; i++)
                {
                    if (g.a[v][i] == 1 &&
                        !visited[i])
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