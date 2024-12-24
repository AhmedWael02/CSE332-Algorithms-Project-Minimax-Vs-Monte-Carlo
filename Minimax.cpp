//
//  Minimax.cpp
//  finalsubmissionalgo
//
//  Created by Ahmed Wael
//

#include <iostream>
#include <vector>
#include <limits>
#include "Board.h"
#include "Minimax.h"

using namespace std;

// Minimax with Alpha-Beta Pruning
int minimax(vector<vector<int>>& board, int depth, bool isMaximizing, int alpha, int beta) {
    int opponent = (isMaximizing) ? 2 : 1;

    if (depth == 0 || isTerminalNode(board)) {
        return evaluateBoard(board, isMaximizing ? 1 : 2);
    }

    vector<int> validMoves = getValidMoves(board);

    if (isMaximizing) {
        int maxEval = INT_MIN;
        for (int column : validMoves) {
            vector<vector<int>> tempBoard = board;
            makeMove(tempBoard, column, 1);

            int eval = minimax(tempBoard, depth - 1, false, alpha, beta);
            maxEval = max(maxEval, eval);
            alpha = max(alpha, eval);

            if (beta <= alpha) break; // Beta cutoff
        }
        return maxEval;
    } else {
        int minEval = INT_MAX;
        for (int column : validMoves) {
            vector<vector<int>> tempBoard = board;
            makeMove(tempBoard, column, opponent);

            int eval = minimax(tempBoard, depth - 1, true, alpha, beta);
            minEval = min(minEval, eval);
            beta = min(beta, eval);

            if (beta <= alpha) break; // Alpha cutoff
        }
        return minEval;
    }
}

// Heuristic Evaluation Function
int evaluateBoard(const vector<vector<int>>& board, int player) {
    int score = 0;
    int opponent = (player == 1) ? 2 : 1;

    // Center column control
    for (int i = 0; i < ROWS; i++) {
        if (board[i][COLUMNS / 2] == player) score += 6;
    }

    // Evaluate rows
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS - 3; j++) {
            vector<int> window = {board[i][j], board[i][j + 1], board[i][j + 2], board[i][j + 3]};
            int playerCount = count(window.begin(), window.end(), player);
            int opponentCount = count(window.begin(), window.end(), opponent);
            if (playerCount == 4) score += 1000;
            else if (playerCount == 3 && opponentCount == 0) score += 50;
            else if (playerCount == 2 && opponentCount == 0) score += 5;
            else if (opponentCount == 3 && playerCount == 0) score -= 80;
        }
    }

    // Evaluate columns
    for (int j = 0; j < COLUMNS; j++) {
        for (int i = 0; i < ROWS - 3; i++) {
            vector<int> window = {board[i][j], board[i + 1][j], board[i + 2][j], board[i + 3][j]};
            int playerCount = count(window.begin(), window.end(), player);
            int opponentCount = count(window.begin(), window.end(), opponent);
            if (playerCount == 4) score += 1000;
            else if (playerCount == 3 && opponentCount == 0) score += 50;
            else if (playerCount == 2 && opponentCount == 0) score += 5;
            else if (opponentCount == 3 && playerCount == 0) score -= 80;
        }
    }

    // Evaluate diagonals (BL to TR)
    for (int i = 3; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS - 3; j++) {
            vector<int> window = {board[i][j], board[i - 1][j + 1], board[i - 2][j + 2], board[i - 3][j + 3]};
            int playerCount = count(window.begin(), window.end(), player);
            int opponentCount = count(window.begin(), window.end(), opponent);
            if (playerCount == 4) score += 1000;
            else if (playerCount == 3 && opponentCount == 0) score += 50;
            else if (playerCount == 2 && opponentCount == 0) score += 5;
            else if (opponentCount == 3 && playerCount == 0) score -= 80;
        }
    }

    // Evaluate diagonals (TL to BR)
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLUMNS - 3; j++) {
            vector<int> window = {board[i][j], board[i + 1][j + 1], board[i + 2][j + 2], board[i + 3][j + 3]};
            int playerCount = count(window.begin(), window.end(), player);
            int opponentCount = count(window.begin(), window.end(), opponent);
            if (playerCount == 4) score += 1000;
            else if (playerCount == 3 && opponentCount == 0) score += 50;
            else if (playerCount == 2 && opponentCount == 0) score += 5;
            else if (opponentCount == 3 && playerCount == 0) score -= 80;
        }
    }

    return score;
}

// Check if the board is a terminal node
bool isTerminalNode(const vector<vector<int>>& board) {
    return checkWin(board, 1) || checkWin(board, 2) || isDraw(board);
}

// AI Move Function
int getBestMove(vector<vector<int>>& board, int player) {
    int bestMove = -1;
    int bestValue = INT_MIN;

    vector<int> validMoves = getValidMoves(board);

    // Block opponent's winning move if possible
    int opponent = (player == 1) ? 2 : 1;
    for (int column : validMoves) {
        vector<vector<int>> tempBoard = board;
        makeMove(tempBoard, column, opponent);
        if (checkWin(tempBoard, opponent)) {
            return column; // Block opponent
        }
    }

    for (int column : validMoves) {
        vector<vector<int>> tempBoard = board;
        makeMove(tempBoard, column, player);

        int boardValue = minimax(tempBoard, 6, false, INT_MIN, INT_MAX); // Depth-limited to 5
        if (boardValue > bestValue) {
            bestValue = boardValue;
            bestMove = column;
        }
    }

    return bestMove;
}
