#ifndef ID3_HPP
#define ID3_HPP
#include <bits/stdc++.h>
#include "helper.hpp"
using namespace std;

shared_ptr<Node> id3(const vector<vector<string>> &data, const vector<string> &headers, vector<int> attribute_indices, int target_index, int depth, int maxDepth, const string &criteria)
{
    auto node = make_shared<Node>();
    node->majorityClass = getMajorityClass(data, target_index);
    // majority class ta ber kore nilam, jate leaf node gulo te use korte pari

    // shob same class naki na
    string firstClass = data[0][target_index];
    bool allSameClass = true;
    for (const auto &row : data)
    {
        if (row[target_index] != firstClass)
        {
            allSameClass = false;
            break;
        }
    }
    if (allSameClass)
    {
        node->isLeaf = true;
        node->value = firstClass;
        return node; // node with majority class  label
    }

    // max depth reached?? or attribute o empty hole must stop ..like depth=10 and atr = 3ta
    if (attribute_indices.empty() || (maxDepth > 0 && depth >= maxDepth))
    {
        node->isLeaf = true;
        node->value = node->majorityClass;
        return node;
    }

    // best attrbute select krbo now for
    int bestAttrIdx = -1;
    double maxGain = -1.0;

    for (int attribute_Index : attribute_indices)
    {
        double currentGain = 0;
        if (criteria == "IG")
        {
            currentGain = calculateInformationGain(data, attribute_Index, target_index);
        }
        else if (criteria == "IGR")
        {
            currentGain = calculateGainRatio(data, attribute_Index, target_index);
        }
        else if (criteria == "NWIG")
        {
            currentGain = calculateNWIG(data, attribute_Index, target_index);
        }

        if (currentGain > maxGain)
        {
            maxGain = currentGain;
            bestAttrIdx = attribute_Index;
        }
    }

    // if (bestAttrIdx == -1 || maxGain == 0)
    // {
    //     node->isLeaf = true;
    //     node->value = node->majorityClass;
    //     return node;
    // }

    node->attribute = headers[bestAttrIdx];
    // best attribute ta ber kore col select

    set<string> uniqueValues;
    for (const auto &row : data)
    {
        uniqueValues.insert(row[bestAttrIdx]);
    }

    // new list of attributes colns for recursion exluding the prev best one
    vector<int> newAttrIndices;
    for (int idx : attribute_indices)
    {
        if (idx != bestAttrIdx)
        {
            newAttrIndices.push_back(idx);
        }
    }

    // Recursively build korbo now bakigula r jnneo !!
    for (const string &val : uniqueValues)
    {
        vector<vector<string>> subset;
        for (const auto &row : data)
        {
            if (row[bestAttrIdx] == val)
            {
                subset.push_back(row);
            }
        }

        // age subset for each unique value of the best atr  column

        // if (subset.empty())
        // {
        //     auto leafNode = make_shared<Node>();
        //     leafNode->isLeaf = true;
        //     leafNode->value = node->majorityClass;
        //     node->children[val] = leafNode;
        // }
        // else
        // {
        node->children[val] = id3(subset, headers, newAttrIndices, target_index, depth + 1, maxDepth, criteria);
        //}
    }

    return node;
}

string predict(shared_ptr<Node> node, const vector<string> &row, const vector<string> &headers)
{
    if (node->isLeaf)
    {
        return node->value;
    }

    // atrribute r index ta ber korbo in that given node fromm the headers
    int attribute_Index = -1;
    for (int i = 0; i < headers.size(); ++i)
    {
        if (headers[i] == node->attribute)
        {
            attribute_Index = i;
            break;
        }
    }

    if (attribute_Index == -1)
    {
        return node->majorityClass;
    }

    string value = row[attribute_Index];
    if (node->children.find(value) != node->children.end())
    {
        return predict(node->children[value], row, headers);
    }
    else
    {
        // what if new valye pailam jetar node e nai tree te OMG !!!
        return node->majorityClass;
    }
}

void evaluateDecisionTree(shared_ptr<Node> root, const vector<vector<string>> &testData, const vector<string> &headers)
{
    if (testData.empty())
    {
        cout << "No test data to evaluate." << endl;
        return;
    }
    int correctPredictions = 0;
    int target_index = headers.size() - 1;

    for (const auto &row : testData)
    {
        string prediction = predict(root, row, headers);
        if (prediction == row[target_index])
        {
            correctPredictions++;
        }
    }

    double accuracy = 100.0 * correctPredictions / testData.size();
    cout << "Accuracy: " << accuracy << "% (" << correctPredictions << "/" << testData.size() << ")" << endl;
}

#endif
