//
//  main.cpp
//  finalsubmissionalgo
//
//  Created by Ahmed Wael
//

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "Board.h"
#include "Minimax.h"
#include "MonteCarloTreeSearch.h"
#include "Node.h"

using namespace std;

int main() {
    
    srand(static_cast<unsigned int>(time(0)));
    
    vector<vector<int>> board(ROWS, vector<int>(COLUMNS, 0));
    initializeBoard(board);

    int currentPlayer = 1;
    
    int aiAlgorithmChoice;
    cout << "Choose AI algorithm:\n1. Minimax with Alpha-Beta Pruning\n2. Monte Carlo Tree Search\nEnter choice: ";
    cin >> aiAlgorithmChoice;

    while (true) {
        printBoard(board);
        
        int column;

        if (currentPlayer == 1) {
            //Human Player
            cout << "Player 1, enter a column (0-6): ";
            cin >> column;
            
            if (!isValidMove(board, column)) {
                cout << "Invalid move! Try again." << endl;
                continue;
            }
        } else {
            //AI Player
            cout << "AI is making a move..." << endl;
            
            if (aiAlgorithmChoice == 1) {
                column = getBestMove(board, currentPlayer);
            } else {
                column = monteCarloTreeSearch(board, currentPlayer);
            }
        }

        makeMove(board, column, currentPlayer);

        if (checkWin(board, currentPlayer)) {
            printBoard(board);
            cout << "Player " << currentPlayer << " wins!" << endl;
            break;
        }

        if (isDraw(board)) {
            printBoard(board);
            cout << "It's a draw!" << endl;
            break;
        }

        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

    return 0;
}

