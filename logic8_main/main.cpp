#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <cstdlib>
#include <ctime>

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
        cout << "3. BFS using standard queue\n";
        cout << "4. BFS using adjacency lists\n";
        cout << "5. BFS using linked queue\n";
        cout << "6. Compare queue implementations\n";
        cout << "0. Exit\n";
        cout << "============================\n";

        int choice;

        cout << "Choose: ";
        cin >> choice;

        if (choice == 0)
        {
            break;
        }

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

            // Если граф уже был создан,
            // сначала освобождаем его память.

            if (g.a != nullptr)
            {
                freeGraph(g);
            }

            g = createGraph(n);

            generateGraph(g, edgeProbability, loopProbability);

            cout << "Graph generated successfully.\n";
        }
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
        else if (choice == 3)
        {
            if (g.a == nullptr)
            {
                cout << "Generate graph first.\n";
            }
            else
            {
                printOrder(bfsMatrixQueue(g));
            }
        }
        else if (choice == 4)
        {
            if (g.a == nullptr)
            {
                cout << "Generate graph first.\n";
            }
            else
            {
                vector<vector<int>> list = matrixToList(g);

                printOrder(bfsListQueue(list));
            }
        }
        else if (choice == 5)
        {
            if (g.a == nullptr)
            {
                cout << "Generate graph first.\n";
            }
            else
            {
                printOrder(bfsMatrixLinkedQueue(g));
            }
        }
        else if (choice == 6)
        {
            compareQueues();
        }
        else
        {
            cout << "Unknown menu option.\n";
        }
    }

    if (g.a != nullptr)
    {
        freeGraph(g);
    }

    cout << "Program finished.\n";

    return 0;
}