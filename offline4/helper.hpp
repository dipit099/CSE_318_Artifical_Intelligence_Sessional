#ifndef HELPER_HPP
#define HELPER_HPP

#include <bits/stdc++.h>
using namespace std;

struct Node
{
    string attribute;
    string value;
    bool isLeaf;
    map<string, shared_ptr<Node>> children;  ///shared ptr nice ! mem usage komae rki..auto free kore fele
    string majorityClass;

    Node() : isLeaf(false) {}
};

double calculateEntropy(const vector<vector<string>> &data, int target_index)
{
    map<string, int> current_data_label_counts;
    for (const auto &row : data)
    {
        current_data_label_counts[row[target_index]]++;
    }

    double entropy = 0.0;
    int totalSamples = data.size();
    if (totalSamples == 0)
        return 0;

    for (const auto &pair : current_data_label_counts)
    {
        double probability = (double)pair.second / totalSamples;
        if (probability > 0)
        {
            entropy -= probability * log2(probability);
        }
    }
    return entropy;
}

double calculateInformationGain(const vector<vector<string>> &data, int attribute_Index, int target_index)
{
    double totalEntropy = calculateEntropy(data, target_index);
    map<string, vector<vector<string>>> subsets;

    for (const auto &row : data)
    {
        subsets[row[attribute_Index]].push_back(row);
    }

    double weightedEntropy = 0.0;
    int totalSamples = data.size();

    for (const auto &pair : subsets)
    {
        double subsetSize = pair.second.size();
        if (totalSamples > 0)
        {
            double subsetEntropy = calculateEntropy(pair.second, target_index);
            weightedEntropy += (subsetSize / totalSamples) * subsetEntropy;
        }
    }

    return totalEntropy - weightedEntropy; // as per formula of sirs slide
}

double calculateIntrinsicValue(const vector<vector<string>> &data, int attribute_Index)
{
    map<string, int> valueCounts;
    for (const auto &row : data)
    {
        valueCounts[row[attribute_Index]]++;
    }

    double intrinsicValue = 0.0;
    int totalSamples = data.size();
    if (totalSamples == 0)
        return 0;

    for (const auto &pair : valueCounts)
    {
        double proportion = (double)pair.second / totalSamples;
        if (proportion > 0)
        {
            intrinsicValue -= proportion * log2(proportion);
        }
    }
    return intrinsicValue;
}

double calculateGainRatio(const vector<vector<string>> &data, int attribute_Index, int target_index)
{
    double ig = calculateInformationGain(data, attribute_Index, target_index);
    double iv = calculateIntrinsicValue(data, attribute_Index);
    return (iv == 0) ? 0 : ig / iv;
}

double calculateNWIG(const vector<vector<string>> &data, int attribute_Index, int target_index)
{
    double ig = calculateInformationGain(data, attribute_Index, target_index);
    set<string> uniqueValues;
    for (const auto &row : data)
    {
        uniqueValues.insert(row[attribute_Index]);
    }
    double k = uniqueValues.size();
    double S = data.size();

    if (S == 0)
        return 0;

    double penalty = (k > 1) ? (log2(k + 1)) : 1;
    double sizeAdjustment = (1.0 - (k - 1) / S);

    return (ig / penalty) * sizeAdjustment;
}

string getMajorityClass(const vector<vector<string>> &data, int target_index)
{

    map<string, int> current_data_label_counts;
    for (const auto &row : data)
    {
        current_data_label_counts[row[target_index]]++;
    }

    string majorityClass;
    int maxCount = -1;
    for (const auto &pair : current_data_label_counts)
    {
        if (pair.second > maxCount)
        {
            maxCount = pair.second;
            majorityClass = pair.first;
        }
    }
    return majorityClass;
}


#endif