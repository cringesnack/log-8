
#define _CRT_SECURE_NO_WARNINGS

#include "Benchmark.h"
#include "BFS.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <vector>
#include <string>

using namespace std;
using namespace chrono;

// Измерение времени стандартной очереди
double benchmarkStandardQueue(
    const Graph& g,
    int repetitions)
{
    auto start = high_resolution_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        vector<int> result = bfsMatrixQueue(g, 1);
    }

    auto finish = high_resolution_clock::now();

    duration<double, milli> elapsed = finish - start;

    return elapsed.count();
}

// Измерение времени собственной очереди
double benchmarkLinkedQueue(
    const Graph& g,
    int repetitions)
{
    auto start = high_resolution_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        vector<int> result = bfsMatrixLinkedQueue(g, 1);
    }

    auto finish = high_resolution_clock::now();

    duration<double, milli> elapsed = finish - start;

    return elapsed.count();
}

// Сравнение очередей
void compareQueues()
{
    int count;

    cout << "\nHow many graph sizes? ";
    cin >> count;

    if (count <= 0)
    {
        cout << "Invalid number.\n";
        return;
    }

    vector<int> sizes(count);

    cout << "Enter graph sizes:\n";

    for (int i = 0; i < count; i++)
    {
        cin >> sizes[i];

        if (sizes[i] <= 0 || sizes[i] > 2000)
        {
            cout << "Invalid graph size.\n";
            return;
        }
    }

    int edgeProbability;
    int loopProbability;
    int repetitions;

    cout << "Enter edge probability (0..100): ";
    cin >> edgeProbability;

    cout << "Enter loop probability (0..100): ";
    cin >> loopProbability;

    cout << "Enter number of repetitions: ";
    cin >> repetitions;

    if (edgeProbability < 0 || edgeProbability > 100 ||
        loopProbability < 0 || loopProbability > 100 ||
        repetitions <= 0)
    {
        cout << "Invalid parameters.\n";
        return;
    }

    cout << "\n";

    cout << "N"
        << setw(20) << "queue (ms)"
        << setw(25) << "linked queue (ms)"
        << "\n";

    cout << string(65, '-') << "\n";

    for (int n : sizes)
    {
        Graph g = createGraph(n);

        generateGraph(g, edgeProbability, loopProbability);

        double standardTime =
            benchmarkStandardQueue(g, repetitions);

        double linkedTime =
            benchmarkLinkedQueue(g, repetitions);

        cout << setw(5) << n
            << setw(20) << fixed << setprecision(3)
            << standardTime
            << setw(25) << linkedTime
            << "\n";

        freeGraph(g);
    }
}