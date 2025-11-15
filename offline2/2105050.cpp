#include "Algorithm.hpp"
#include "EdgeObject.hpp"
#include <bits/stdc++.h>
using namespace std;

vector<vector<double>> solution;
int solCountIndex = 0;

void generateCSV(int inputFileCount, const vector<int> &algoChoice);

int main(int argc, char *argv[])
{
    vector<int> algoChoice;

    if (argc > 1)
    {
        for (int i = 1; i < argc; i++)
        {
            algoChoice.push_back(stoi(argv[i]));
        }
    }
    else
    {
        algoChoice.insert(algoChoice.end(), {1, 2, 3, 4, 5});
    }

    freopen("out.txt", "w", stdout);
    cout << "Outfile is opened\n";
    int inputFileCount = 54; // Changed to 2 to match your example

    for (int j = 0; j < inputFileCount; j++)
    {
        cout << "######################################################################## INPUT FILE COUNT " << j + 1 << endl;
        solution.push_back(vector<double>());
        string fileCount = to_string(j + 1);
        string inputFileName = "input/g" + fileCount + ".rud";
        cout << "inputFileName = " << inputFileName << endl;

        freopen(inputFileName.c_str(), "r", stdin);
        if (stdin == NULL)
        {
            cerr << "Error opening file: " << inputFileName << endl;
            return 1;
        }

        int vertex, edge;
        cin >> vertex >> edge;
        vector<EdgeObject *> myEdges;

        for (int i = 0; i < edge; i++)
        {
            int v1, v2, w;
            cin >> v1 >> v2 >> w;
            myEdges.push_back(new EdgeObject(v1, v2, w));
        }

        solution[j].push_back(vertex);
        solution[j].push_back(edge);
        Algorithm *myAlgo = new Algorithm(&myEdges, vertex);

        if (find(algoChoice.begin(), algoChoice.end(), 1) != algoChoice.end())
        {
            double ans = myAlgo->RandomizedMaxCut(N_for_RandomizedMaxCut);
            solution[j].push_back(ans);
        }

        if (find(algoChoice.begin(), algoChoice.end(), 2) != algoChoice.end())
        {
            WrappedObject wrapper = myAlgo->Greedy_1();
            solution[j].push_back(wrapper.cutWeight);
        }
        // cout << "1" << endl;
        if (find(algoChoice.begin(), algoChoice.end(), 3) != algoChoice.end())
        {
            WrappedObject wrapper = myAlgo->Semi_Greedy_1(alphaValue);
            solution[j].push_back(wrapper.cutWeight);
        }

        if (find(algoChoice.begin(), algoChoice.end(), 4) != algoChoice.end())
        {
            double avgValue = myAlgo->localSearchAvg(localSearchIteration);
            solution[j].push_back(localSearchIteration);
            solution[j].push_back(avgValue);
        }

        if (find(algoChoice.begin(), algoChoice.end(), 5) != algoChoice.end())
        {
            double bestValue = myAlgo->GRASP(maxIterations);
            solution[j].push_back(maxIterations);
            solution[j].push_back(bestValue);
        }

        // delete myAlgo;
    }

    cout << "Solution vector contents:\n";
    for (const auto &row : solution)
    {
        for (double val : row)
        {
            cout << fixed << setprecision(2) << val << " ";
        }
        cout << endl;
    }

    generateCSV(inputFileCount, algoChoice);
    fclose(stdin);
    fclose(stdout);
    return 0;
}

void generateCSV(int inputFileCount, const vector<int> &algoChoice)
{
    ofstream outFile("results.csv");
    if (!outFile)
    {
        cerr << "Error opening output file." << endl;
        return;
    }

    // Header - use comma delimiters and proper quoting
    outFile << "\"Name\",\"|V| or n\",\"|E| or m\"";

    if (find(algoChoice.begin(), algoChoice.end(), 1) != algoChoice.end())
        outFile << ",\"Simple Randomized\"";
    if (find(algoChoice.begin(), algoChoice.end(), 2) != algoChoice.end())
        outFile << ",\"Simple greedy\"";
    if (find(algoChoice.begin(), algoChoice.end(), 3) != algoChoice.end())
        outFile << ",\"Semi Greedy\"";
    if (find(algoChoice.begin(), algoChoice.end(), 4) != algoChoice.end())
        outFile << ",\"Local_Search_Iteration\",\"Local_Search_Avg\"";
    if (find(algoChoice.begin(), algoChoice.end(), 5) != algoChoice.end())
        outFile << ",\"Grasp_Iteration\",\"Grasp_Best_Value\"";

    outFile << ",\"KnownBest\"\n";

    vector<int> knownBest = {
        12078, // G1
        12084, // G2
        12077, // G3
        -1,    // G4
        -1,    // G5
        -1,    // G6
        -1,    // G7
        -1,    // G8
        -1,    // G9
        -1,    // G10
        627,   // G11
        621,   // G12
        645,   // G13
        3187,  // G14
        3169,  // G15
        3172,  // G16
        -1,    // G17
        -1,    // G18
        -1,    // G19
        -1,    // G20
        -1,    // G21
        14123, // G22
        14129, // G23
        14131, // G24
        -1,    // G25
        -1,    // G26
        -1,    // G27
        -1,    // G28
        -1,    // G29
        -1,    // G30
        -1,    // G31
        1560,  // G32
        1537,  // G33
        1541,  // G34
        8000,  // G35
        7996,  // G36
        8009,  // G37
        -1,    // G38
        -1,    // G39
        -1,    // G40
        -1,    // G41
        -1,    // G42
        7027,  // G43
        7022,  // G44
        7020,  // G45
        -1,    // G46
        -1,    // G47
        6000,  // G48
        6000,  // G49
        5988,  // G50
        -1,    // G51
        -1,    // G52
        -1,    // G53
        -1     // G54
    };
    for (int i = 0; i < inputFileCount; ++i)
    {
        string problemName = "G" + to_string(i + 1);
        outFile << "\"" << problemName << "\"";

        int idx = 0;
        int n = (int)solution[i][idx++]; // N
        int m = (int)solution[i][idx++]; // M
        outFile << ",\"" << n << "\",\"" << m << "\"";

        if (find(algoChoice.begin(), algoChoice.end(), 1) != algoChoice.end())
            outFile << ",\"" << fixed << setprecision(2) << solution[i][idx++] << "\"";

        if (find(algoChoice.begin(), algoChoice.end(), 2) != algoChoice.end())
            outFile << ",\"" << fixed << setprecision(0) << solution[i][idx++] << "\"";

        if (find(algoChoice.begin(), algoChoice.end(), 3) != algoChoice.end())
            outFile << ",\"" << fixed << setprecision(0) << solution[i][idx++] << "\"";

        if (find(algoChoice.begin(), algoChoice.end(), 4) != algoChoice.end())
        {
            outFile << ",\"" << (int)solution[i][idx++] << "\"";
            outFile << ",\"" << fixed << setprecision(1) << solution[i][idx++] << "\"";
        }

        if (find(algoChoice.begin(), algoChoice.end(), 5) != algoChoice.end())
        {
            outFile << ",\"" << (int)solution[i][idx++] << "\"";
            outFile << ",\"" << fixed << setprecision(0) << solution[i][idx++] << "\"";
        }

        outFile << ",\"" << knownBest[i] << "\"\n";
    }

    outFile.close();
    cout << "CSV results written to 'results.csv' successfully." << endl;
}