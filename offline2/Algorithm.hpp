#ifndef ALGORITHM_HPP
#define ALGORITHM_HPP

#include "EdgeObject.hpp"
#include "WrappedObject.hpp"
#include <bits/stdc++.h>
using namespace std;
double alphaValue = 1;
int maxIterations = 10;
int localSearchIteration = 5;
int N_for_RandomizedMaxCut = 10;
static mt19937 gen(random_device{}());

class Algorithm
{
private:
    vector<EdgeObject *> *myEdges;
    int vertex;

public:
    Algorithm(vector<EdgeObject *> *Edges, int vertex);
    ~Algorithm();
    void RandomizedGreedyConstruction(vector<bool> &partitionX, vector<bool> &partitionY);
    int calculateCutWeight(const vector<bool> &partitionX, const vector<bool> &partitionY);
    int computeSigma(int currVertex, const vector<bool> &partition);
    double RandomizedMaxCut(int n);
    WrappedObject Greedy_1();
    WrappedObject Semi_Greedy_1(double alpha);

    WrappedObject localSearch(vector<bool> &partitionX, vector<bool> &partitionY);

    double localSearchAvg(int iteration);
    double GRASP(int maxIterations);
};

Algorithm::Algorithm(vector<EdgeObject *> *Edges, int vertex)
{
    this->myEdges = Edges;
    this->vertex = vertex;
    cout << "Vertex =  " << vertex << " No of edges: " << myEdges->size() << endl;
}
Algorithm::~Algorithm()
{

    for (EdgeObject *edge : *myEdges)
    {
        delete edge; // Free each EdgeObject
    }
    delete myEdges; // Free the vector itself
}

double Algorithm::RandomizedMaxCut(int n)
{
    double totalCutWeight = 0;
    vector<bool> partitionX(vertex + 1);
    vector<bool> partitionY(vertex + 1);

    for (int i = 1; i <= n; i++)
    {

        fill(partitionX.begin(), partitionX.end(), false);
        fill(partitionY.begin(), partitionY.end(), false);

        RandomizedGreedyConstruction(partitionX, partitionY);

        int cutWeight = calculateCutWeight(partitionX, partitionY);
        totalCutWeight += cutWeight;
    }

    double avgCutWeight = totalCutWeight / n;
    cout << "########After randomized max cut, cutweight=" << avgCutWeight << endl;
    return avgCutWeight;
}

void Algorithm::RandomizedGreedyConstruction(vector<bool> &partitionX, vector<bool> &partitionY)
{
    uniform_real_distribution<> dis(0.0, 1.0);
    for (int i = 1; i <= vertex; ++i)
    {
        if (dis(gen) >= 0.5)
        {
            partitionX[i] = true;
        }
        else
        {
            partitionY[i] = true;
        }
    }
}

int Algorithm::calculateCutWeight(const vector<bool> &partitionX, const vector<bool> &partitionY)
{
    int cutWeight = 0;
    for (EdgeObject *edge : *myEdges)
    {
        if (partitionX[edge->initial] != partitionX[edge->end])
        {
            cutWeight += edge->weight;
        }
    }
    return cutWeight;
}

int Algorithm::computeSigma(int currVertex, const vector<bool> &partition)
{
    int weight = 0;
    for (EdgeObject *edge : *myEdges)
    {
        if (edge->initial == currVertex || edge->end == currVertex)
        {
            int neighbor = (edge->initial == currVertex) ? edge->end : edge->initial;
            if (partition[neighbor])
            {
                weight += edge->weight;
            }
        }
    }
    return weight;
}

WrappedObject Algorithm::Greedy_1()
{
    vector<bool> X(vertex + 1, false); // Partition X (1-based indexing)
    vector<bool> Y(vertex + 1, false); // Partition Y
    vector<bool> U(vertex + 1, true);  // Unassigned vertices

    // Find edge with maximum weight
    EdgeObject *maxEdge = nullptr;
    for (EdgeObject *edge : *myEdges)
    {
        if (!maxEdge || edge->weight > maxEdge->weight)
        {
            maxEdge = edge;
        }
    }

    // max weight r edge khujbo ..na pele what ?!?
    if (maxEdge)
    {
        X[maxEdge->initial] = true;
        Y[maxEdge->end] = true;
        U[maxEdge->initial] = false;
        U[maxEdge->end] = false;
    }
    else
    {

        X[1] = true;
        U[1] = false;
    }

    // Assign remaining vertices
    for (int z = 1; z <= vertex; ++z)
    {
        if (!U[z])
            continue;

        int weightX = computeSigma(z, Y);
        int weightY = computeSigma(z, X);

        if (weightX > weightY)
        {
            X[z] = true; /// push that vertex to X
        }
        else
        {
            Y[z] = true;
        }
        U[z] = false;
    }

    int cutWeight = calculateCutWeight(X, Y);
    cout << "##############After greedy, cutweight and partitionsizes= "
         << cutWeight << "," << count(X.begin(), X.end(), true) << ","
         << count(Y.begin(), Y.end(), true) << endl;

    return WrappedObject(cutWeight, X, Y);
}

WrappedObject Algorithm::Semi_Greedy_1(double alpha)
{
    vector<bool> partitionX(vertex + 1, false);
    vector<bool> partitionY(vertex + 1, false);
    unordered_set<int> unassigned;
    for (int i = 1; i <= vertex; ++i)
        unassigned.insert(i);

    int maxWeight = INT_MIN;
    EdgeObject *maxEdge = nullptr;
    for (EdgeObject *edge : *myEdges)
    {
        if (edge->weight > maxWeight)
        {
            maxWeight = edge->weight;
            maxEdge = edge;
        }
    }

    if (!maxEdge)
        return WrappedObject(0, partitionX, partitionY);

    int u = maxEdge->initial, v = maxEdge->end;
    partitionX[u] = true;
    partitionY[v] = true;
    unassigned.erase(u);
    unassigned.erase(v);

    vector<int> sigmaX(vertex + 1, 0);
    vector<int> sigmaY(vertex + 1, 0);
    // working with unassigned vertices
    for (int z : unassigned)
    {
        for (EdgeObject *edge : *myEdges)
        {
            int a = edge->initial, b = edge->end, w = edge->weight;
            if (a == z && partitionY[b])
                sigmaX[z] += w;
            if (b == z && partitionY[a])
                sigmaX[z] += w;
            if (a == z && partitionX[b])
                sigmaY[z] += w;
            if (b == z && partitionX[a])
                sigmaY[z] += w;
        }
    }

    mt19937 rng(static_cast<unsigned int>(time(nullptr)));
    while (!unassigned.empty())
    {
        struct Candidate
        {
            int vertex, sigmaX, sigmaY, greedyVal;
        };
        vector<Candidate> candidates;

        for (int z : unassigned)
        {
            int sigX = sigmaX[z];
            int sigY = sigmaY[z];
            int gVal = max(sigX, sigY); // greedyvalye calculated
            candidates.push_back({z, sigX, sigY, gVal});
        }

        int wmin = INT_MAX, wmax = INT_MIN;
        for (const auto &c : candidates)
        {
            wmin = min(wmin, c.greedyVal);
            wmax = max(wmax, c.greedyVal);
        }

        double mu = wmin + alpha * (wmax - wmin);
        vector<Candidate> RCL;
        for (const auto &c : candidates)
        {
            if (c.greedyVal >= mu)
                RCL.push_back(c);
        }

        if (RCL.empty())
            break;

        uniform_int_distribution<int> dist(0, static_cast<int>(RCL.size()) - 1);
        Candidate chosen = RCL[dist(rng)];

        bool toX = chosen.sigmaX >= chosen.sigmaY;
        if (toX)
            partitionX[chosen.vertex] = true;
        else
            partitionY[chosen.vertex] = true;

        for (EdgeObject *edge : *myEdges)
        {
            int a = edge->initial, b = edge->end, w = edge->weight;
            int neighbor = -1;
            if (a == chosen.vertex && unassigned.count(b))
                neighbor = b;
            else if (b == chosen.vertex && unassigned.count(a))
                neighbor = a;
            else
                continue;

            if (toX)
                sigmaY[neighbor] += w;
            else
                sigmaX[neighbor] += w;
        }

        unassigned.erase(chosen.vertex);
    }

    int cutWeight = calculateCutWeight(partitionX, partitionY);
    return WrappedObject(cutWeight, partitionX, partitionY);
}

WrappedObject Algorithm::localSearch(vector<bool> &partitionX, vector<bool> &partitionY)
{
    bool improvement = true;
    vector<int> sigmaX(vertex + 1, 0);
    vector<int> sigmaY(vertex + 1, 0);

    for (EdgeObject *edge : *myEdges)
    {
        int u = edge->initial, v = edge->end, w = edge->weight;

        if (partitionX[u] && partitionX[v])
        {
            sigmaY[u] += w;
            sigmaY[v] += w;
        }
        else if (partitionY[u] && partitionY[v])
        {
            sigmaX[u] += w;
            sigmaX[v] += w;
        }
        else if (partitionX[u] && partitionY[v])
        {
            sigmaX[v] += w;
            sigmaY[u] += w;
        }
        else if (partitionY[u] && partitionX[v])
        {
            sigmaX[u] += w;
            sigmaY[v] += w;
        }
    }

    while (improvement)
    {
        improvement = false;
        int maxDelta = 0, movedVertex = -1;
        bool moveToY = false;

        for (int v = 1; v <= vertex; ++v)
        {
            if (partitionX[v])
            {
                int gain = sigmaX[v] - sigmaY[v];
                if (gain > maxDelta)
                {
                    maxDelta = gain;
                    movedVertex = v;
                    moveToY = true;
                }
            }
            else if (partitionY[v])
            {
                int gain = sigmaY[v] - sigmaX[v];
                if (gain > maxDelta)
                {
                    maxDelta = gain;
                    movedVertex = v;
                    moveToY = false;
                }
            }
        }

        if (maxDelta > 0)
        {
            improvement = true;
            if (moveToY)
            {
                partitionX[movedVertex] = false;
                partitionY[movedVertex] = true;
            }
            else
            {
                partitionY[movedVertex] = false;
                partitionX[movedVertex] = true;
            }

            for (EdgeObject *edge : *myEdges)
            {
                int u = edge->initial, v = edge->end, w = edge->weight;
                int neighbor = (u == movedVertex) ? v : (v == movedVertex) ? u
                                                                           : -1;
                if (neighbor == -1)
                    continue;

                if (partitionX[movedVertex])
                {
                    if (partitionX[neighbor])
                    {
                        sigmaY[neighbor] -= w;
                        sigmaX[neighbor] += w;
                    }
                    else if (partitionY[neighbor])
                    {
                        sigmaX[neighbor] += w;
                        sigmaY[neighbor] -= w;
                    }
                }
                else
                {
                    if (partitionY[neighbor])
                    {
                        sigmaX[neighbor] -= w;
                        sigmaY[neighbor] += w;
                    }
                    else if (partitionX[neighbor])
                    {
                        sigmaY[neighbor] += w;
                        sigmaX[neighbor] -= w;
                    }
                }
            }
        }
    }

    int cutWeight = calculateCutWeight(partitionX, partitionY);
    cout << "##############After local search, cutweight and paritionsizes= "
         << cutWeight << "," << count(partitionX.begin(), partitionX.end(), true)
         << "," << count(partitionY.begin(), partitionY.end(), true) << endl;

    return WrappedObject(cutWeight, partitionX, partitionY);
}

double Algorithm::localSearchAvg(int iteration)
{
    double totalWeight = 0;

    vector<bool> partitionX(vertex + 1);
    vector<bool> partitionY(vertex + 1);

    for (int i = 0; i < iteration; ++i)
    {
        // Reset partitions
        fill(partitionX.begin(), partitionX.end(), false);
        fill(partitionY.begin(), partitionY.end(), false);

        // Random construction
        RandomizedGreedyConstruction(partitionX, partitionY);

        // Run local search using vector<bool> partitions
        WrappedObject result = localSearch(partitionX, partitionY);

        totalWeight += result.cutWeight;
    }

    double avg = totalWeight / iteration;
    // cout << "#########After local search iterations, avgweight= " << avg << endl;
    return avg;
}

double Algorithm::GRASP(int maxIterations)
{
    // cout << "## Doing GRASP" << endl;
    // cout << "No of Iterations = " << maxIterations << endl;

    double bestCutWeight = -1;
    int sameBestValueIteration = 0;
    int maxLimitWithoutChange = 5;

    vector<bool> bestPartitionX(vertex + 1, false);
    vector<bool> bestPartitionY(vertex + 1, false);

    for (int i = 1; i <= maxIterations; i++)
    {

        WrappedObject initial = Semi_Greedy_1(alphaValue);
        // Step 2: Improve using local search
        WrappedObject improved = localSearch(initial.partitionX, initial.partitionY);
        double currentCutWeight = improved.cutWeight;

        if (currentCutWeight <= bestCutWeight)
        {
            sameBestValueIteration++;
            if (sameBestValueIteration >= maxLimitWithoutChange)
                break;
        }
        else
        {
            bestCutWeight = currentCutWeight;
            bestPartitionX = improved.partitionX;
            bestPartitionY = improved.partitionY;
            sameBestValueIteration = 1;
        }
    }

    // Print final best solution
    // cout << "##########End!! Best Cut Weight: " << bestCutWeight << endl;
    // cout << "Best Partition X: ";
    // for (int i = 1; i <= vertex; ++i)
    // {
    //     if (bestPartitionX[i])
    //         cout << i << " ";
    // }
    // cout << "\nBest Partition Y: ";
    // for (int i = 1; i <= vertex; ++i)
    // {
    //     if (bestPartitionY[i])
    //         cout << i << " ";
    // }
    // cout << endl;

    return bestCutWeight;
}

#endif
