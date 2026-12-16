
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

#include "Graph.h"
#include "BFS.h"
#include "Benchmark.h"

using namespace std;

int main()
{
    srand((unsigned int)time(nullptr));

    Graph g = { 0, nullptr };

    while (true)
    {
        cout << "\n==========================\n";
        cout << "1. Generate graph\n";
        cout << "2. Print adjacency matrix\n";
        cout << "3. Print adjacency list\n";
        cout << "4. BFS using standard queue\n";
        cout << "5. BFS using adjacency lists\n";
        cout << "6. BFS using linked queue\n";
        cout << "7. Compare queue implementations\n";
        cout << "0. Exit\n";
        cout << "==========================\n";

        int choice;

        cout << "Choose: ";
        cin >> choice;

        if (choice == 0)
        {
            break;
        }

        // Генерация графа
        if (choice == 1)
        {
            int n;
            int edgeProbability;
            int loopProbability;

            cout << "Enter number of vertices: ";
            cin >> n;

            if (n <= 0 || n > 2000)
            {
                cout << "Invalid graph size.\n";
                continue;
            }

            cout << "Enter edge probability (0..100): ";
            cin >> edgeProbability;

            cout << "Enter loop probability (0..100): ";
            cin >> loopProbability;

            if (edgeProbability < 0 || edgeProbability > 100 ||
                loopProbability < 0 || loopProbability > 100)
            {
                cout << "Invalid probability.\n";
                continue;
            }

            // Освобождаем предыдущий граф
            if (g.a != nullptr)
            {
                freeGraph(g);
            }

            g = createGraph(n);

            generateGraph(g, edgeProbability, loopProbability);

            cout << "Graph generated successfully.\n";
        }

        // Вывод матрицы смежности
        else if (choice == 2)
        {
            if (g.a == nullptr)
            {
                cout << "Generate graph first.\n";
            }
            else
            {
                printGraph(g);
            }
        }

        // Вывод списка смежности
        else if (choice == 3)
        {
            if (g.a == nullptr)
            {
                cout << "Generate graph first.\n";
            }
            else
            {
                vector<vector<int>> list = matrixToList(g);

                printAdjacencyList(list);
            }
        }

        // BFS со стандартной очередью
        else if (choice == 4)
        {
            if (g.a == nullptr)
            {
                cout << "Generate graph first.\n";
            }
            else
            {
                int startVertex;

                cout << "Enter start vertex (1-" << g.n << "): ";
                cin >> startVertex;

                if (startVertex < 1 || startVertex > g.n)
                {
                    cout << "Invalid start vertex.\n";
                }
                else
                {
                    printOrder(bfsMatrixQueue(g, startVertex));
                }
            }
        }

        // BFS со списками смежности
        else if (choice == 5)
        {
            if (g.a == nullptr)
            {
                cout << "Generate graph first.\n";
            }
            else
            {
                int startVertex;

                cout << "Enter start vertex (1-" << g.n << "): ";
                cin >> startVertex;

                if (startVertex < 1 || startVertex > g.n)
                {
                    cout << "Invalid start vertex.\n";
                }
                else
                {
                    vector<vector<int>> list = matrixToList(g);

                    printOrder(bfsListQueue(list, startVertex));
                }
            }
        }

        // BFS с собственной очередью
        else if (choice == 6)
        {
            if (g.a == nullptr)
            {
                cout << "Generate graph first.\n";
            }
            else
            {
                int startVertex;

                cout << "Enter start vertex (1-" << g.n << "): ";
                cin >> startVertex;

                if (startVertex < 1 || startVertex > g.n)
                {
                    cout << "Invalid start vertex.\n";
                }
                else
                {
                    printOrder(bfsMatrixLinkedQueue(g, startVertex));
                }
            }
        }

        // Сравнение очередей
        else if (choice == 7)
        {
            compareQueues();
        }

        else
        {
            cout << "Unknown menu option.\n";
        }
    }

    // Освобождение памяти перед завершением
    if (g.a != nullptr)
    {
        freeGraph(g);
    }

    cout << "Program finished.\n";

    return 0;
}
