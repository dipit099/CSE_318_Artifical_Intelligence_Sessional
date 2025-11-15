#include <bits/stdc++.h>
using namespace std;
#include "BoardConfig.hpp"

class Heuristic
{
public:
    int function_number = -1;

    void setFunction()
    {
        cout << "Press 1 for Hamming Distance" << endl;
        cout << "Press 2 for Manhattan Distance" << endl;
        cout << "Press 3 for Euclian Distance " << endl;
        cout << "Press 4 for Linear Conflict " << endl;
        cin >> this->function_number;
        // cout << "Function no set to = " << this->function_number;
    }
    int calculateHamming(BoardConfig *boardConfig)
    {
        int order = boardConfig->order;
        int count = 0;
        int h_n = 0;
        for (int i = 0; i < boardConfig->order; i++)
        {
            for (int j = 0; j < boardConfig->order; j++)
            {
                count++;
                if (boardConfig->board[i][j] != 0 && boardConfig->board[i][j] != count)
                    h_n++;
            }
        }
        boardConfig->h_cost = h_n;
        // cout << "setting cost " << boardConfig->h_cost << endl;
        return h_n;
    }
    int calculateManhattan(BoardConfig *boardConfig)
    {
        int order = boardConfig->order;
        int total = 0;
        for (int i = 0; i < boardConfig->order; i++)
        {
            for (int j = 0; j < boardConfig->order; j++)
            {
                if (boardConfig->board[i][j] != 0)
                {
                    int goal_row = floor((boardConfig->board[i][j] - 1) / order);
                    int goal_col = (boardConfig->board[i][j] - 1) % order;
                    // cout << "for - " << boardConfig->board[i][j] << " row_d= " << abs(goal_row - i) << " col_d= " << abs(goal_col - j) << endl;
                    // cout << goal_row << " " << i << " " << goal_col << " " << j << endl;

                    total += abs(goal_row - i) + abs(goal_col - j);
                }
            }
        }

        boardConfig->h_cost = total;

        return total;
    }
    double calculateEuclidean(BoardConfig *boardConfig)
    {
        int order = boardConfig->order;
        double total = 0;
        for (int i = 0; i < boardConfig->order; i++)
        {
            for (int j = 0; j < boardConfig->order; j++)
            {
                if (boardConfig->board[i][j] != 0)
                {
                    int goal_row = floor((boardConfig->board[i][j] - 1) / order);
                    int goal_col = (boardConfig->board[i][j] - 1) % order;
                    // cout << boardConfig->board[i][j] << " distance= " << (goal_row - i) * (goal_row - i) + (goal_col - j) * (goal_col - j) << endl;
                    total += sqrt((goal_row - i) * (goal_row - i) + (goal_col - j) * (goal_col - j));
                    // cout << total << endl;
                }
            }
        }
        boardConfig->h_cost = total;
        return total;
    }

    int calculateLinearConflict(BoardConfig *boardConfig)
    {
        int order = boardConfig->order;
        int hamming = calculateManhattan(boardConfig);
        int linearConflict = 0;
        // row wise check
        for (int i = 0; i < boardConfig->order; i++) // set row
        {
            for (int j = 0; j < boardConfig->order; j++) // col
            {
                for (int k = j + 1; k < boardConfig->order; k++)
                { // col continuous
                    int goal_row_1 = floor((boardConfig->board[i][j] - 1) / order);
                    int goal_row_2 = floor((boardConfig->board[i][k] - 1) / order);
                    if (goal_row_1 == goal_row_2 && goal_row_2 == i && boardConfig->board[i][j] > boardConfig->board[i][k])
                    {
                        linearConflict++;
                        // cout << "row wise betn " << boardConfig->board[i][j] << " and " << boardConfig->board[i][k] << endl;
                    }
                }
            }
        }
        // col wise check
        for (int j = 0; j < boardConfig->order; j++) // col set
        {
            for (int i = 0; i < boardConfig->order; i++)
            {
                for (int k = i + 1; k < boardConfig->order; k++)
                { // col continuous
                    int goal_col_1 = (boardConfig->board[i][j] - 1) % order;
                    int goal_col_2 = (boardConfig->board[k][j] - 1) % order;
                    if (goal_col_1 == goal_col_2 && goal_col_1 == j && boardConfig->board[i][j] > boardConfig->board[k][j])
                    {
                        linearConflict++;
                        // cout << "coln wise betn " << boardConfig->board[i][j] << " and " << boardConfig->board[k][j] << endl;
                    }
                }
            }
        }
        boardConfig->h_cost = hamming;
        return hamming + 2 * linearConflict;
    }

    int find_h_cost(BoardConfig *boardConfig)
    {
        if (function_number == 1)
            return calculateHamming(boardConfig);
        else if (function_number == 2)
            return calculateManhattan(boardConfig);
        else if (function_number == 3)
            return calculateEuclidean(boardConfig);
        else if (function_number == 4)
            return calculateLinearConflict(boardConfig);
    }
};
