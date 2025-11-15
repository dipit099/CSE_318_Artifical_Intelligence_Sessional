#include <bits/stdc++.h>
#include "id3.hpp"
using namespace std;

int inputFile = 2;

bool naValues = false;
int DEBUG = 0;
string datasetPath = "";
bool ignoreIDCol;

void writeDataToCSV(const vector<vector<string>> &data, const vector<string> &headers, const string &filename);
string trim_start_end_spaces(const string &str);
vector<vector<string>> missingDataProcess(const vector<vector<string>> &data, const vector<string> &headers);
bool isNumeric(const string &s);
void preprocessRangeColumns(vector<vector<string>> &data, const vector<string> &headers);

void printTree(shared_ptr<Node> node, int level = 0, const string &branch_name = "")
{
    if (!node)
        return;

    for (int i = 0; i < level; ++i)
        cout << "|   ";

    if (!branch_name.empty())
    {
        cout << branch_name << ": ";
    }

    if (node->isLeaf)
    {
        cout << "Leaf -> Class: " << node->value << endl;
    }
    else
    {
        cout << "Node -> Attribute: " << node->attribute << endl;
        for (const auto &child : node->children)
        {
            printTree(child.second, level + 1, child.first);
        }
    }
}
int countNodes(shared_ptr<Node> node)
{
    if (!node)
        return 0;

    if (node->isLeaf)
        return 1;

    int count = 1;
    for (const auto &child : node->children)
    {
        count += countNodes(child.second);
    }
    return count;
}
int findMaxDepth(shared_ptr<Node> node, int currentDepth)
{
    if (!node)
        return currentDepth - 1;

    if (node->isLeaf)
        return currentDepth;

    int maxDepth = currentDepth;
    for (const auto &child : node->children)
    {
        maxDepth = max(maxDepth, findMaxDepth(child.second, currentDepth + 1));
    }
    return maxDepth;
}

int main(int argc, char *argv[])
{
    if (inputFile == 1)
    {
        datasetPath = "Datasets/iris.csv";
        ignoreIDCol = true;
    }
    else if (inputFile == 2)
    {
        datasetPath = "Datasets/adult.data";
        ignoreIDCol = false;
    }

    // start time
    auto start = chrono::high_resolution_clock::now();

    if (argc < 3)
    {
        cout << "Usage: " << argv[0] << " <criteria> <maxDepth>" << endl;
        cout << "Example: " << argv[0] << " IG 3" << endl;
        return 1;
    }
    string criteria = argv[1];
    int maxDepth = atoi(argv[2]);
    if (maxDepth == 0)
        maxDepth = INT32_MAX;

    if (maxDepth < 0)
    {
        cout << "maxDepth should be a non-negative integer." << endl;
        return 1;
    }
    if (criteria != "IG" && criteria != "IGR" && criteria != "NWIG")
    {
        cout << "Invalid criteria. Use IG, IGR, or NWIG." << endl;
        return 1;
    }

    ifstream datasetFile(datasetPath);
    if (!datasetFile.is_open())
    {
        cerr << "Error opening dataset file: " << datasetPath << endl;
        return 1;
    }
    vector<string> headers;
    string line;
    string header;

    // ignore id coln and header ber krbo
    if (ignoreIDCol && getline(datasetFile, line))
    {
        stringstream ss(line);

        while (getline(ss, header, ','))
        {
            if (header == "Id")
            {
                continue;
            }
            header = trim_start_end_spaces(header);
            headers.push_back(header);
        }
    }
    else
    {
        headers = {"age", "workclass", "sampling_weight", "education", "education-number", "marital-status",
                   "occupation", "relationship", "race", "sex", "capital-gain",
                   "capital-loss", "hours-per-week", "native-country", "income"};
    }
    if (DEBUG)
    {
        cout << "Criteria: " << criteria << endl;
        cout << "Max Depth: " << (maxDepth == 0 ? "No Pruning" : to_string(maxDepth)) << endl;
    }

    vector<vector<string>> data;

    while (getline(datasetFile, line))
    // first row already read hye gese in input1 so ekhn
    // datasetfile pointing to 2nd row
    {
        stringstream ss(line);
        string value;
        vector<string> rowData;

        while (getline(ss, value, ','))
        {
            value = trim_start_end_spaces(value);
            if (value == "?")
            {
                value = "NA";
                naValues = true; // so preprocss korbo ektupore !!
            }
            rowData.push_back(value);
        }

        if (ignoreIDCol && !rowData.empty())
        {
            rowData.erase(rowData.begin()); // jehetu ID wala so ignore korbo
        }

        if (!rowData.empty())
        {
            data.push_back(rowData);
        }
    }
    datasetFile.close();

    if (naValues)
    {
        data = missingDataProcess(data, headers);
        // if (DEBUG)
        // {
        //     cout << "NA values replaced with mode." << endl;
        // }
    }
    // writeDataToCSV(data, headers, "handle_missin_data.csv");

    preprocessRangeColumns(data, headers);
    // writeDataToCSV(data, headers, "preprocessed_data.csv");

    srand(time(0));
    random_shuffle(data.begin(), data.end());

    int trainSize = data.size() * 0.8;
    vector<vector<string>> trainData(data.begin(), data.begin() + trainSize);
    vector<vector<string>> testData(data.begin() + trainSize, data.end());

    if (DEBUG)
    {
        cout << "Training data size: " << trainData.size() << endl;
        cout << "Testing data size: " << testData.size() << endl;
    }

    // cout << "Last row of testing data: ";
    // if (!testData.empty())
    // {
    //     for (const auto &value : testData.back())
    //     {
    //         cout << value << " ";
    //     }
    //     cout << endl;
    // }

    vector<int> attribute_indices;
    for (int i = 0; i < headers.size() - 1; ++i)
    {
        attribute_indices.push_back(i);
    }
    int target_index = headers.size() - 1;

    auto root = id3(trainData, headers, attribute_indices, target_index, 0, maxDepth, criteria);
    if (DEBUG)
    {
        cout << "Decision tree built successfully." << endl;
    }

    evaluateDecisionTree(root, testData, headers);

    if (DEBUG)
    {
        cout << "\n--- Decision Tree Structure ---" << endl;
        printTree(root);
        cout << "--- End of Tree ---" << endl;
    }

    int totalNodes = countNodes(root);
    cout << "Total nodes in the decision tree: " << totalNodes << endl;

    int maxDepthOfTree = findMaxDepth(root, 1);

    cout << "Max depth of the decision tree: " << maxDepthOfTree << endl;

    // end time
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "Execution time: " << duration.count() << " milliseconds" << endl;

    return 0;
}

string trim_start_end_spaces(const string &str)
{
    int start = str.find_first_not_of(" \t\r\n");
    int end = str.find_last_not_of(" \t\r\n");
    return (start == string::npos || end == string::npos) ? "" : str.substr(start, end - start + 1);
}

vector<vector<string>> missingDataProcess(const vector<vector<string>> &data, const vector<string> &headers)
{
    vector<vector<string>> processedData = data;
    int numColumns = headers.size();

    for (int col = 0; col < numColumns; ++col)
    {
        bool columnIsNumeric = true;
        for (const auto &row : data)
        {
            string dataValue = row[col];
            if (dataValue == "NA")
            {
                continue;
            }

            else if (!isNumeric(row[col]))
            {
                columnIsNumeric = false;
                break;
            }
        }
        if (!columnIsNumeric)
        {
            map<string, int> frequencyMap;
            // finding the frequency of each value in the column
            for (const auto &row : processedData)
            {
                if (row[col] != "NA")
                {
                    frequencyMap[row[col]]++;
                }
            }

            if (frequencyMap.empty())
                continue;

            string mode = frequencyMap.begin()->first;
            int maxCount = 0;
            for (const auto &pair : frequencyMap)
            {
                if (pair.second > maxCount)
                {
                    maxCount = pair.second;
                    mode = pair.first;
                }
            }

            for (auto &row : processedData)
            {
                if (row[col] == "NA")
                {
                    row[col] = mode;
                }
            }
        }
        else
        {
            // for numeric , mean data
            double sum = 0.0;
            int count = 0;
            for (const auto &row : processedData)
            {
                if (row[col] != "NA")
                {
                    sum += stod(row[col]);
                    count++;
                }
            }

            double mean = sum / count;
            for (auto &row : processedData)
            {
                if (row[col] == "NA")
                {
                    row[col] = to_string(mean);
                }
            }
        }
    }

    return processedData;
}

bool isNumeric(const string &s)
{
    if (s.empty())
        return false;
    char *p;
    strtod(s.c_str(), &p);
    return (*p == 0);
}

void preprocessRangeColumns(vector<vector<string>> &data, const vector<string> &headers)
{
    if (data.empty())
        return;
    int numColumns = headers.size();
    int numRows = data.size();

    for (int col = 0; col < numColumns; ++col)
    {
        bool columnIsNumeric = true;
        for (const auto &row : data)
        {
            string dataValue = row[col];
            if (dataValue == "NA")
            {
                continue;
            }

            else if (!isNumeric(row[col]))
            {
                columnIsNumeric = false;
                break;
            }
        }

        if (columnIsNumeric)
        {
            set<double> uniqueValues;
            for (int row = 0; row < numRows; ++row)
            {
                uniqueValues.insert(stod(data[row][col]));
            }

            if (uniqueValues.size() > 1)
            {
                if (DEBUG)
                    cout << "Discretizing column: " << headers[col] << endl;
                double minVal = *uniqueValues.begin();
                double maxVal = *uniqueValues.rbegin();
                double range = maxVal - minVal;

                if (range == 0)
                    continue;
                // All values are the same, no need to bin

                double step = range / 3.0;

                for (int row = 0; row < numRows; ++row)
                {
                    double value = stod(data[row][col]);
                    if (value <= minVal + step)
                    {
                        data[row][col] = "Low_" + headers[col];
                    }
                    else if (value <= minVal + 2 * step)
                    {
                        data[row][col] = "Medium_" + headers[col];
                    }
                    else
                    {
                        data[row][col] = "High_" + headers[col];
                    }
                }
            }
        }
    }
}

void writeDataToCSV(const vector<vector<string>> &data, const vector<string> &headers, const string &filename)
{
    ofstream outFile(filename);
    if (!outFile.is_open())
    {
        cerr << "Error opening output file: " << filename << endl;
        return;
    }
    for (int i = 0; i < headers.size(); ++i)
    {
        outFile << headers[i] << (i < headers.size() - 1 ? "," : "");
    }
    outFile << "\n";

    for (const auto &row : data)
    {
        for (int i = 0; i < row.size(); ++i)
        {
            outFile << row[i] << (i < row.size() - 1 ? "," : "");
        }
        outFile << "\n";
    }

    outFile.close();
}