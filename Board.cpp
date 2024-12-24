//
//  Board.cpp
//  finalsubmissionalgo
//
//  Created by Ahmed Wael
//

#include <iostream>
#include <vector>
#include "Board.h"

using namespace std;

void initializeBoard(vector<vector<int>>& board) {
    for (int i = 0; i < ROWS; i++) {
        fill(board[i].begin(), board[i].end(), 0);
    }
}


void printBoard(const vector<vector<int>>& board) {
    cout << endl;
    for (const auto& row : board) {
        for (int cell : row) {
            if (cell == 0) cout << ". ";
            else if (cell == 1) cout << "X ";
            else if (cell == 2) cout << "O ";
        }
        cout << endl;
    }
    cout << "0 1 2 3 4 5 6" << endl;
}


bool isValidMove(const vector<vector<int>>& board, int column) {
    if (column < 0 || column >= COLUMNS) return false;
    return board[0][column] == 0; // Top row is empty
}


bool makeMove(vector<vector<int>>& board, int column, int player) {
    for (int i = ROWS - 1; i >= 0; i--) {
        if (board[i][column] == 0) {
            board[i][column] = player;
            return true;
        }
    }
    return false;
}


bool checkWin(const vector<vector<int>>& board, int player) {
    // Check rows
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS - 3; j++) {
            if (board[i][j] == player && board[i][j + 1] == player &&
                board[i][j + 2] == player && board[i][j + 3] == player)
                return true;
        }
    }

    // Check columns
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            if (board[i][j] == player && board[i + 1][j] == player &&
                board[i + 2][j] == player && board[i + 3][j] == player)
                return true;
        }
    }

    // Check diagonals (BL to TR)
    for (int i = 3; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS - 3; j++) {
            if (board[i][j] == player && board[i - 1][j + 1] == player &&
                board[i - 2][j + 2] == player && board[i - 3][j + 3] == player)
                return true;
        }
    }

    // Check diagonals (TL to BR)
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLUMNS - 3; j++) {
            if (board[i][j] == player && board[i + 1][j + 1] == player &&
                board[i + 2][j + 2] == player && board[i + 3][j + 3] == player)
                return true;
        }
    }

    return false;
}


bool isDraw(const vector<vector<int>>& board) {
    for (int j = 0; j < COLUMNS; j++) {
        if (board[0][j] == 0) return false;
    }
    return true;
}


vector<int> getValidMoves(const vector<vector<int>>& board) {
    vector<int> validMoves;
    for (int j = 0; j < COLUMNS; j++) {
        if (isValidMove(board, j)) {
            validMoves.push_back(j);
        }
    }
    return validMoves;
}

