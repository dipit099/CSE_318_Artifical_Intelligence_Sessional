#ifndef ALGORITHM_HPP
#define ALGORITHM_HPP

#include "EdgeObject.hpp"
#include <bits/stdc++.h>
using namespace std;
double alphaValue = 1;
static mt19937 gen(random_device{}());
int N_for_RandomizedMaxCut = 10;
int maxIterations = 10;
int localSearchIteration = 5;
class WrappedObject
{
public:
    double cutWeight;
    unordered_set<int> partitionX, partitionY;

    WrappedObject(double cutWeight, unordered_set<int> partitionX, unordered_set<int> partitionY)
    {
        this->cutWeight = cutWeight;
        this->partitionX = partitionX;
        this->partitionY = partitionY;
    }
};

class Algorithm
{
private:
    vector<EdgeObject *> *myEdges;
    int vertex;

public:
    Algorithm(vector<EdgeObject *> *Edges, int vertex);
    ~Algorithm();
    void RandomizedGreedyConstruction(unordered_set<int> &partitionX, unordered_set<int> &partitionY);
    int calculateCutWeight(unordered_set<int> &partitionX, unordered_set<int> &partitionY);
    int computeSigma(int currVertex, unordered_set<int> &partition);
    double RandomizedMaxCut(int n);
    WrappedObject Greedy_1();
    WrappedObject Semi_Greedy_1(double alpha);

    WrappedObject localSearch(unordered_set<int> &partitionX, unordered_set<int> &partitionY);

    double localSearchAvg(int iteration);
    double GRASP(int maxIterations);
};

Algorithm::Algorithm(vector<EdgeObject *> *Edges, int vertex)
{
    this->myEdges = Edges;
    this->vertex = vertex;
    cout << "Vertex =  " << vertex << " No of edges: " << myEdges->size() << endl; // Output size of the vector
}

Algorithm::~Algorithm()
{
    // Destructor to clean up the vector of edges
    for (EdgeObject *edge : *myEdges)
    {
        delete edge; // Free each EdgeObject
    }
    delete myEdges; // Free the vector itself
}

double Algorithm::RandomizedMaxCut(int n)
{
    int totalCutWeight = 0;
    for (int i = 1; i <= n; i++)
    {
        // cout << "Iteration for RandomizedMaxCut = " << i << endl;
        unordered_set<int> partitionX, partitionY; // set use korle faster hoy 0(1) on average.

        // Perform randomized construction for the entire set of vertices
        RandomizedGreedyConstruction(partitionX, partitionY);

        // After construction, calculate the cut weight for the current partition
        int cutWeight = calculateCutWeight(partitionX, partitionY);
        // cout << "cutWeight= " << cutWeight << endl;
        totalCutWeight += cutWeight;
    }
    // Compute the average cut weight
    double avgCutWeight = totalCutWeight / (double)n;
    // cout << "avgCutWeight=" << avgCutWeight << endl;
    cout << "########After randomized max cut, cutweight=" << avgCutWeight << endl;
    return avgCutWeight;
}

void Algorithm::RandomizedGreedyConstruction(unordered_set<int> &partitionX, unordered_set<int> &partitionY)

{

    for (int i = 1; i <= vertex; i++)
    {
        static uniform_real_distribution<> dis(0.0, 1.0);
        double randomValue = dis(gen);

        // cout << "vertex " << i << " randomvalue " << randomValue << endl;
        if (randomValue >= 0.5)
        {
            partitionX.insert(i);
        }
        else
        {
            partitionY.insert(i);
        }
    }
}

int Algorithm::calculateCutWeight(unordered_set<int> &partitionX, unordered_set<int> &partitionY)
{
    int cutWeight = 0;

    for (EdgeObject *edge : *myEdges)
    {
        // Check if the endpoints belong to different partitions
        bool inX = partitionX.find(edge->initial) != partitionX.end();
        bool inY = partitionX.find(edge->end) != partitionX.end();

        if (inX != inY) // one is in X, the other is not => edge crosses partitions
        {
            cutWeight += edge->weight;
        }
    }

    return cutWeight;
}

int Algorithm::computeSigma(int currVertex, unordered_set<int> &partition)
{
    int weight = 0;
    for (EdgeObject *edge : *myEdges)
    {

        // jeta visited hynai (i)...
        if (edge->initial == currVertex || edge->end == currVertex)
        {
            int neighbor = (edge->initial == currVertex) ? edge->end : edge->initial;
            // ALERT :: neigbhbor Y te paisi so i holo X e dhorbo
            if (partition.find(neighbor) != partition.end()) // neighbor is in partitionY
            {
                weight += edge->weight; // edge would cross the cut
            }
        }
    }
    return weight;
}

WrappedObject Algorithm::Greedy_1()
{
    unordered_set<int> partitionX, partitionY;

    vector<bool> visited(vertex + 1, false); // Track if a vertex is already assigned

    // Step 1: Find the edge with the maximum weight
    EdgeObject *maxEdge = nullptr;
    for (EdgeObject *edge : *myEdges)
    {
        if (maxEdge == nullptr)
        {
            maxEdge = edge;
        }
        else if (edge->weight > maxEdge->weight)
        {
            maxEdge = edge;
        }
    }

    // Step 2: Assign vertices of the maximum weight edge to different partitions
    partitionX.insert(maxEdge->initial);
    partitionY.insert(maxEdge->end);
    visited[maxEdge->initial] = true;
    visited[maxEdge->end] = true;

    // Step 3: Assign remaining vertices to maximize the cut weight
    for (int i = 1; i <= vertex; i++)
    {
        if (!visited[i])
        {
            int weightX = computeSigma(i, partitionY);

            int weightY = computeSigma(i, partitionX);

            // Add the vertex to the partition that maximizes the cut weight
            if (weightX > weightY)
            {
                partitionX.insert(i);
            }
            else
            {
                partitionY.insert(i);
            }
            visited[i] = true;
        }
    }

    // Output the partitions and cut weight
    int cutWeight = calculateCutWeight(partitionX, partitionY);

    cout << "##############After greedy, cutweight and paritionsizes= " << cutWeight << "," << partitionX.size() << "," << partitionY.size() << endl;
    return WrappedObject(cutWeight, partitionX, partitionY);
}

WrappedObject Algorithm::Semi_Greedy_1(double alpha)
{
    unordered_set<int> partitionX, partitionY;
    vector<bool> visited(vertex + 1, false); // 1-based indexing

    // Step 1: Find edge with max weight
    EdgeObject *maxEdge = nullptr;
    int maxWeight = INT_MIN;
    for (EdgeObject *edge : *myEdges)
    {
        if (edge->weight > maxWeight)
        {
            maxWeight = edge->weight;
            maxEdge = edge;
        }
    }

    if (!maxEdge)
        return WrappedObject(0, partitionX, partitionY); // Safety check

    int u = maxEdge->initial;
    int v = maxEdge->end;

    partitionX.insert(u);
    partitionY.insert(v);
    visited[u] = visited[v] = true;

    vector<int> unassigned;
    for (int i = 1; i <= vertex; ++i)
    {
        if (!visited[i])
            unassigned.push_back(i);
    }

    // Initialize sigmaX and sigmaY once at the beginning
    unordered_map<int, int> sigmaX, sigmaY;

    // Calculate initial sigma values for all unassigned vertices
    for (EdgeObject *edge : *myEdges)
    {
        int a = edge->initial;
        int b = edge->end;
        int w = edge->weight;

        // Check edges between assigned and unassigned vertices
        if (visited[a] && !visited[b])
        {
            if (partitionX.count(a))
                sigmaX[b] += w;
            else if (partitionY.count(a))
                sigmaY[b] += w;
        }
        else if (visited[b] && !visited[a])
        {
            if (partitionX.count(b))
                sigmaX[a] += w;
            else if (partitionY.count(b))
                sigmaY[a] += w;
        }
    }

    while (!unassigned.empty())
    {
        unordered_map<int, int> greedyValue;
        int wmin = INT_MAX, wmax = INT_MIN;

        // Compute greedy value = max(σX, σY) and find wmin/wmax
        for (int v : unassigned)
        {
            int val = max(sigmaX[v], sigmaY[v]);
            greedyValue[v] = val;
            wmin = min(wmin, val);
            wmax = max(wmax, val);
        }

        double mu = wmin + alpha * (wmax - wmin);

        // Build RCL
        vector<int> RCL;
        for (int v : unassigned)
        {
            if (greedyValue[v] >= mu)
                RCL.push_back(v);
        }

        if (RCL.empty())
            RCL = unassigned;

        // Pick randomly from RCL
        int chosen = RCL[rand() % RCL.size()];

        // Assign to partition based on max sigma
        if (sigmaX[chosen] > sigmaY[chosen])
        {
            partitionY.insert(chosen); // More connection to X → place in Y
        }
        else
        {
            partitionX.insert(chosen); // More connection to Y → place in X
        }

        visited[chosen] = true;

        // Remove chosen vertex from unassigned list
        unassigned.erase(remove(unassigned.begin(), unassigned.end(), chosen), unassigned.end());

        // Update sigma values for neighbors of the chosen vertex
        for (EdgeObject *edge : *myEdges)
        {
            int a = edge->initial;
            int b = edge->end;
            int w = edge->weight;

            // If edge connects chosen vertex with an unassigned vertex
            if (a == chosen && !visited[b])
            {
                // Update based on which partition chosen was placed in
                if (partitionX.count(chosen))
                    sigmaX[b] += w;
                else if (partitionY.count(chosen))
                    sigmaY[b] += w;
            }
            else if (b == chosen && !visited[a])
            {
                // Update based on which partition chosen was placed in
                if (partitionX.count(chosen))
                    sigmaX[a] += w;
                else if (partitionY.count(chosen))
                    sigmaY[a] += w;
            }
        }
    }

    // Ensure both partitions are non-empty
    if (partitionX.empty() && !partitionY.empty())
    {
        int any = *partitionY.begin();
        partitionX.insert(any);
        partitionY.erase(any);
    }
    else if (partitionY.empty() && !partitionX.empty())
    {
        int any = *partitionX.begin();
        partitionY.insert(any);
        partitionX.erase(any);
    }

    int cutWeight = calculateCutWeight(partitionX, partitionY);
    cout << "[Semi-Greedy] Final Cut = " << cutWeight << " | X = " << partitionX.size() << ", Y = " << partitionY.size() << endl;
    return WrappedObject(cutWeight, partitionX, partitionY);
}

WrappedObject Algorithm::localSearch(unordered_set<int> &partitionX, unordered_set<int> &partitionY)
{
    bool improvement = true;
    unordered_map<int, int> sigmaX, sigmaY;

    // Precompute sigma values for each vertex in X and Y using computeSigma
    for (int v : partitionX)
    {
        sigmaX[v] = computeSigma(v, partitionX);
        sigmaY[v] = computeSigma(v, partitionY);
    }

    for (int v : partitionY)
    {
        sigmaX[v] = computeSigma(v, partitionX);
        sigmaY[v] = computeSigma(v, partitionY);
    }

    // Perform local search while improvements are found
    while (improvement)
    {
        improvement = false;
        int maxDelta = 0;
        int movedVertex = -1;
        bool moveToY = false;

        // Combine both partitions to check all vertices
        unordered_set<int> allVertices;
        allVertices.insert(partitionX.begin(), partitionX.end());
        allVertices.insert(partitionY.begin(), partitionY.end());

        // Check all vertices for potential moves
        for (int v : allVertices)
        {
            int gain = 0;
            if (partitionX.count(v))
            {
                // Vertex is in partition X, try moving it to Y
                gain = sigmaX[v] - sigmaY[v];
                if (gain > maxDelta)
                {
                    maxDelta = gain;
                    movedVertex = v;
                    moveToY = true;
                }
            }
            else if (partitionY.count(v))
            {
                // Vertex is in partition Y, try moving it to X
                gain = sigmaY[v] - sigmaX[v];
                if (gain > maxDelta)
                {
                    maxDelta = gain;
                    movedVertex = v;
                    moveToY = false;
                }
            }
        }

        // If a better move is found, make the move
        if (maxDelta > 0)
        {
            improvement = true;
            if (moveToY)
            {
                // Move vertex from X to Y
                partitionX.erase(movedVertex);
                partitionY.insert(movedVertex);
            }
            else
            {
                // Move vertex from Y to X
                partitionY.erase(movedVertex);
                partitionX.insert(movedVertex);
            }

            // Update sigma values for neighbors of the moved vertex
            for (EdgeObject *edge : *myEdges)
            {
                int u = edge->initial, v = edge->end, w = edge->weight;
                int neighbor = (u == movedVertex) ? v : (v == movedVertex) ? u
                                                                           : -1;
                if (neighbor == -1)
                    continue;

                // Update sigma values based on the partition the moved vertex belongs to
                if (partitionX.count(movedVertex)) // Moved to X
                {
                    if (partitionX.count(neighbor)) // Neighbor in X
                    {
                        sigmaY[neighbor] -= w;
                        sigmaX[neighbor] += w;
                    }
                    else if (partitionY.count(neighbor)) // Neighbor in Y
                    {
                        sigmaX[neighbor] += w;
                        sigmaY[neighbor] -= w;
                    }
                }
                else // Moved to Y
                {
                    if (partitionY.count(neighbor)) // Neighbor in Y
                    {
                        sigmaX[neighbor] -= w;
                        sigmaY[neighbor] += w;
                    }
                    else if (partitionX.count(neighbor)) // Neighbor in X
                    {
                        sigmaY[neighbor] += w;
                        sigmaX[neighbor] -= w;
                    }
                }
            }
        }
    }

    // Calculate and return the final cut weight
    int cutWeight = calculateCutWeight(partitionX, partitionY);
    cout << "##############After local search, cutweight and partition sizes= "
         << cutWeight << "," << partitionX.size() << "," << partitionY.size() << endl;

    return WrappedObject(cutWeight, partitionX, partitionY);
}

double Algorithm::GRASP(int maxIterations)
{
    cout << "## Doing GRASP" << endl;
    cout << "No of Iterations = " << maxIterations << endl;

    unordered_set<int> partitionX, partitionY;
    double bestCutWeight = -1;
    int sameBestValueIteration = 0;
    int maxLimitWithoutChange = 5; // Set a limit for no improvement

    unordered_set<int> bestpartitionX, bestpartitionY;

    // Iterate over the maximum number of iterations
    for (int i = 1; i <= maxIterations; i++)
    {
        // Initialize partition vectors for this iteration
        // cout << "Iteration num = " << i << endl;

        // Build a greedy randomized solution using Semi-Greedy or RandomizedMaxCut
        // RandomizedGreedyConstruction(partitionX_local, partitionY_local);
        WrappedObject wrapper = Semi_Greedy_1(alphaValue); // Ensure this method is properly implemented
        // cout << "Before local search ## partitionX_local size = " << partitionX_local.size() << endl;
        unordered_set<int> partitionX_local = wrapper.partitionX;
        unordered_set<int> partitionY_local = wrapper.partitionY;

        // Perform local search to improve the solution
        WrappedObject lastWrapper = localSearch(partitionX_local, partitionY_local);
        double currentCutWeight = lastWrapper.cutWeight;

        // Ensure this method is implemented
        // cout << "####Current Weight after local Search = " << currentCutWeight << endl;

        // Critical section to safely update bestCutWeight and partitions
        {
            if (currentCutWeight <= bestCutWeight)
            {
                sameBestValueIteration++; // Increase iteration without improvement

                // Check if we have reached the limit for unchanged best values
                if (sameBestValueIteration >= maxLimitWithoutChange)
                {
                    break; // Stop search early if no improvement is found for maxLimitWithoutChange iterations
                }
            }
            else if (currentCutWeight > bestCutWeight)
            {
                // Update the best solution found
                bestCutWeight = currentCutWeight;
                bestpartitionX = partitionX_local;
                bestpartitionY = partitionY_local;

                // Reset sameBestValueIteration since we found a new best value
                sameBestValueIteration = 1;
            }
        }

        // Output the current best cut weight (optional)
        // cout << "Iteration " << i << " - Current Best Cut Weight: " << bestCutWeight << endl
        //      << endl;
        ;
    }

    // Final best cut weight after all iterations or early stopping
    cout << "##########End!! Best Cut Weight: " << bestCutWeight << endl;
    return bestCutWeight;
}

double Algorithm::localSearchAvg(int iteration)
{
    double avgWeight = 0;

    for (int i = 0; i < iteration; i++)
    {
        unordered_set<int> partitionX, partitionY;
        RandomizedGreedyConstruction(partitionX, partitionY);
        WrappedObject wrapper = localSearch(partitionX, partitionY);
        avgWeight += wrapper.cutWeight;
    }
    avgWeight = avgWeight / iteration;
    cout << "#########After local search iterations, avgweight= " << avgWeight << endl;
    return avgWeight;
}
#endif
