#include <bits/stdc++.h>
using namespace std;
#include "Heuristic.hpp"

class CompareByScore
{
public:
    bool operator()(BoardConfig *a, BoardConfig *b) const
    {
        if ((a->g_cost + a->h_cost) != (b->g_cost + b->h_cost))
            return (a->g_cost + a->h_cost) > (b->g_cost + b->h_cost); // Min-heap based on the score
        return a->h_cost > b->h_cost;
    }
};
class CompareBoardConfigPtrs
{
public:
    bool operator()(const BoardConfig *a, const BoardConfig *b) const
    {
        return a->board < b->board;
    }
};

priority_queue<BoardConfig *, vector<BoardConfig *>, CompareByScore> pq;
set<BoardConfig *, CompareBoardConfigPtrs> closedList;
Heuristic myHeuristic = Heuristic();
int explored = 0, expanded = 0;
void updatePQ(BoardConfig *currentBoard, BoardConfig *newBoard);
void findOptimalSol(BoardConfig *myBoard);

int main()
{
    ofstream outFile("output.txt");

    // Check if the file is open
    if (!outFile)
    {
        cerr << "Unable to open file" << endl;
        return 1; // Exit if the file cannot be opened
    }
    streambuf *originalCoutBuffer = cout.rdbuf(); // Save the original buffer
    cout.rdbuf(outFile.rdbuf());

    string inputFilename = "board_input.txt";
    ifstream inputFile(inputFilename);
    if (!inputFile)
    {
        cerr << "Unable to open file " << inputFilename << endl;
        return 1;
    }

    int k;
    cin >> k;
    BoardConfig myBoard(k); // new deya means dynamically allocate..jeta free korte hy alada kore

    myBoard.inputFromFile(inputFilename); // Take input from the file
    // myBoard.display();
    if (!myBoard.isSolvable())
    {
        cout << "Unsolvable puzzle" << endl;
        return 0;
    }

    findOptimalSol(&myBoard);
    return 0;
}

void updatePQ(BoardConfig *currentBoard, BoardConfig *newBoard)
{
    if (newBoard->isSolvable() && closedList.find(newBoard) == closedList.end()) // UPDATEEEEEE
    {
        myHeuristic.find_h_cost(newBoard);

        newBoard->g_cost = currentBoard->g_cost + 1;

        newBoard->parentptr = currentBoard;
        // cout << "Address of newBoard before pushing: " << &newBoard << endl;

        pq.push(newBoard); // Push the object into the priority queue

        expanded++;
    }
    return;
}
// currentboard = myboard // create a seperate copy
// push korle new copy created
//  pop korlam and then set e dukhaileo new copy was created

void findOptimalSol(BoardConfig *myBoard)
{

    myHeuristic.setFunction();
    cout << "Input Heuristic value " << myHeuristic.function_number << endl;
    // cout << "lets check Heuristic value " << myBoard.h_cost << endl;

    BoardConfig *currentBoard = myBoard; // seperate copy
    // cout << "Address of myBoard before pushing: " << myBoard << endl;
    // cout << "Address of currentBoard before pushing: " << currentBoard << endl;
    pq.push(currentBoard);
    expanded++;
    // cout << "Address of currentBoard after pushing: " << pq.top() << endl;
    BoardConfig *firstBoard = currentBoard;
    while (1)
    {
        if (!pq.empty())
        {
            // cout << "Address of currentBoard before topping: " << pq.top() << endl;
            currentBoard = pq.top(); // gives copy of top element

            closedList.insert(currentBoard); // copy is inserted here

            pq.pop();

            if (currentBoard->isGoal())
            {
                // cout << "Found the goal state" << endl;
                // currentBoard->display();
                cout << endl
                     << endl;
                cout << "Minimum number of moves = " << currentBoard->g_cost << endl;
                // cout << "$$$$$$$$$$$$$$  Printing the optimal path  $$$$$$$$$$$$$$$$$$$$$" << endl;

                int move_no = 0;
                stack<BoardConfig *> boardSolutionStack;
                while (currentBoard != nullptr)
                {
                    boardSolutionStack.push(currentBoard);
                    currentBoard = currentBoard->parentptr;
                }

                // Now pop the elements from the stack and display them
                while (!boardSolutionStack.empty())
                {
                    // cout << "Move " << move_no << endl;
                    boardSolutionStack.top()->display();
                    boardSolutionStack.pop();
                    move_no++;
                }

                cout << "Total nodes explored: " << explored << endl;
                cout << "Total nodes expanded: " << expanded << endl;
                return;
            }
            explored++;
        }

        pair<int, int> blankPos = currentBoard->blankPosition();
        // cout << "New blankposition = " << blankPos.first << " " << blankPos.second << endl;
        // cout << endl;
        int left = blankPos.second - 1;
        int right = blankPos.second + 1;
        int top = blankPos.first - 1;
        int bottom = blankPos.first + 1;
        if (left >= 0)
        {
            // move, set parent  ,find g_n, h_n ,check if solvable and not in closed already then add to closedlist(if min) , set child ptr
            BoardConfig *newBoard = currentBoard->moveOnePiece(blankPos.first, blankPos.second, blankPos.first, left);
            // newBoard.display();
            updatePQ(currentBoard, newBoard);
        }
        if (right < currentBoard->order)
        {
            BoardConfig *newBoard = currentBoard->moveOnePiece(blankPos.first, blankPos.second, blankPos.first, right);
            updatePQ(currentBoard, newBoard);
        }
        if (top >= 0)
        {
            BoardConfig *newBoard = currentBoard->moveOnePiece(blankPos.first, blankPos.second, top, blankPos.second);
            updatePQ(currentBoard, newBoard);
        }
        if (bottom < currentBoard->order)
        {
            BoardConfig *newBoard = currentBoard->moveOnePiece(blankPos.first, blankPos.second, bottom, blankPos.second);
            updatePQ(currentBoard, newBoard);
        }
    }
    return;
}
