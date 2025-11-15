#include <bits/stdc++.h>
using namespace std;

class BoardConfig
{
public:
    vector<vector<int>> board;
    int g_cost;
    int h_cost;
    int order;
    BoardConfig *parentptr;
    BoardConfig *childptr;

    BoardConfig(int k)
    {
        order = k;
        g_cost = 0;
        h_cost = 0;
        board.resize(order, vector<int>(order));
        parentptr = nullptr;
        childptr = nullptr;
    }
    ~BoardConfig()
    {
        // cout << "########Destructing BoardConfig object#############" << endl;
    }

    void input()
    {
        cout << "Let's take input for the board:" << endl;
        // cout << "order = " << order << endl;
        for (int i = 0; i < order; i++)
        {
            for (int j = 0; j < order; j++)
            {
                cin >> board[i][j];
            }
        }
    }

    void display() const
    {
        // cout << "Current board:" << endl;

        for (int i = 0; i < order; i++)
        {
            for (int j = 0; j < order; j++)
            {
                cout << board[i][j] << " ";
            }
            cout << endl;
        }
        // cout << "Order= " << this->order << endl;
        // cout << "gcost " << g_cost << " hcost " << h_cost << endl;
        // cout << "------------------------------";
        cout << endl;

    }

    void displayFlattened()
    {
        vector<int> flattenedBoard = flatten();
        cout << "Flattened Board: ";
        for (int i = 0; i < flattenedBoard.size(); i++)
        {
            cout << flattenedBoard[i] << " ";
        }
        cout << endl;
    }

    BoardConfig *moveOnePiece(int p, int q, int r, int s)
    {
        BoardConfig *newBoard = new BoardConfig(*this); // Create a new object dynamically
        int temp = newBoard->board[p][q];
        newBoard->board[p][q] = newBoard->board[r][s];
        newBoard->board[r][s] = temp;
        return newBoard; // Return pointer to the dynamically allocated object
    }

    vector<int> flatten()
    {
        vector<int> linearBoard;
        for (int i = 0; i < order; i++)
        {
            for (int j = 0; j < order; j++)
            {
                if (board[i][j] != 0)
                {
                    linearBoard.push_back(board[i][j]);
                }
            }
        }
        return linearBoard;
    }

    int findNoOfInversions(vector<int> flattenedList)
    {
        int noOfInversions = 0;
        for (int i = 0; i < flattenedList.size(); i++)
        {
            for (int j = i + 1; j < flattenedList.size(); j++)
            {
                if (flattenedList[i] > flattenedList[j])
                {
                    noOfInversions++;
                }
            }
        }
        return noOfInversions;
    }

    int findBlankRowNo()
    {
        for (int i = 0; i < order; i++)
        {
            for (int j = 0; j < order; j++)
            {
                if (board[i][j] == 0)
                {
                    return order - i;
                }
            }
        }
        return -1;
    }

    pair<int, int> blankPosition()
    {
        for (int i = 0; i < order; i++)
        {
            for (int j = 0; j < order; j++)
            {
                if (board[i][j] == 0)
                {
                    return {i, j};
                }
            }
        }
        return {-1, -1};
    }

    bool isSolvable()
    {
        vector<int> flattenedBoard = this->flatten();
        // cout << "flatten done" << endl;
        // displayFlattened();
        int noOfInversions = findNoOfInversions(flattenedBoard);
        // cout << "no of inversion " << noOfInversions << endl;
        int blankRowNo = findBlankRowNo();
        // cout << "Blank row number from bottom " << blankRowNo << endl;
        // cout << this->order << " is the order of new board " << endl;
        if (order % 2 != 0 && noOfInversions % 2 == 0)
        {
            // out << "returning true";
            return true;
        }
        else if (order % 2 == 0)
        {
            if ((noOfInversions % 2 != 0) && (blankRowNo % 2 == 0))
            {
                return true;
            }
            else if ((noOfInversions % 2 == 0) && (blankRowNo % 2 != 0))
            {
                return true;
            }
        }
        // cout << "return false";
        return false;
    }

    bool isGoal()
    {
        int count = 1;
        for (int i = 0; i < order; i++)
        {
            for (int j = 0; j < order; j++)
            {
                if (board[i][j] != 0 && board[i][j] != count)
                {
                    return false;
                }
                count++;
            }
        }
        return true;
    }

    void inputFromFile(const string &filename)
    {
        ifstream inputFile(filename);

        if (!inputFile)
        {
            cerr << "Unable to open file " << filename << endl;
            exit(1);
        }

        // cout << "Reading from file: " << filename << endl;
        for (int i = 0; i < order; i++)
        {
            for (int j = 0; j < order; j++)
            {
                inputFile >> board[i][j];
            }
        }

        inputFile.close();
    }
};