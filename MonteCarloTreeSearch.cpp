//
//  MonteCarloTreeSearch.cpp
//  finalsubmissionalgo
//
//  Created by Ahmed Wael
//

#include <vector>
#include <cmath>
#include <algorithm>
#include "Board.h"
#include "MonteCarloTreeSearch.h"
#include "Node.h"


using namespace std;

// Monte Carlo Tree Search Algorithm
int monteCarloTreeSearch(vector<vector<int>>& board, int player) {
    Node* root = new Node(board, player, nullptr);

    
    vector<int> validMoves = getValidMoves(board);
    
    for (int move : validMoves) {
        vector<vector<int>> tempBoard = board;
        makeMove(tempBoard, move, player);
        if (checkWin(tempBoard, player)) {
            delete root;
            return move; // Immediate winning move
        }
    }

    int opponent = (player == 1) ? 2 : 1;
    for (int move : validMoves) {
        vector<vector<int>> tempBoard = board;
        makeMove(tempBoard, move, opponent);
        if (isThreat(tempBoard, opponent)) {
            delete root;
            return move; // Block opponent's potential threat
        }
    }
    

    // Simulation
    for (int i = 0; i < SIMULATIONS; i++) {
        Node* selectedNode = selectNode(root);
        if (selectedNode->visits == 0) {
            expandNode(selectedNode);
        }
        int result = simulateRandomPlayout(selectedNode);
        backpropagate(selectedNode, result);
    }

    Node* bestChild = nullptr;
    double bestWinRate = -1.0;
    for (Node* child : root->children) {
        double winRate = static_cast<double>(child->wins) / child->visits;
        if (winRate > bestWinRate) {
            bestWinRate = winRate;
            bestChild = child;
        }
    }

    int bestMove = -1;
    if (bestChild) {
        for (int col = 0; col < COLUMNS; col++) {
            if (board != bestChild->board) {
                bestMove = col;
                break;
            }
        }
    }

    delete root;
    return bestMove;
}

Node* selectNode(Node* node) {
    while (!node->children.empty()) {
        double bestUCB = -1.0;
        Node* bestChild = nullptr;
        for (Node* child : node->children) {
            double ucb = (child->visits == 0) ? numeric_limits<double>::max()
            : static_cast<double>(child->wins) / child->visits + EXPLORATION_CONSTANT * sqrt(log(node->visits) / child->visits);
            if (ucb > bestUCB) {
                bestUCB = ucb;
                bestChild = child;
            }
        }
        node = bestChild;
    }
    return node;
}

void expandNode(Node* node) {
    vector<int> validMoves = getValidMoves(node->board);
    for (int move : validMoves) {
        vector<vector<int>> newBoard = node->board;
        makeMove(newBoard, move, node->player);
        node->children.push_back(new Node(newBoard, 3 - node->player, node));
    }
}

int simulateRandomPlayout(Node* node) {
    vector<vector<int>> tempBoard = node->board;
    int currentPlayer = node->player;
    while (true) {
        vector<int> validMoves = getValidMoves(tempBoard);
        if (validMoves.empty()) return 0; // Draw

        // Assign weights to moves
        vector<pair<int, double>> weightedMoves;
        for (int move : validMoves) {
            double weight = 1.0 / abs(COLUMNS / 2 - move + 1); // Bias towards center
            weightedMoves.push_back({move, weight});
        }

        // Sort moves by weight (descending)
        sort(weightedMoves.begin(), weightedMoves.end(), [](auto& a, auto& b) {
            return a.second > b.second;
        });

        int chosenMove = weightedMoves[0].first; // Pick the most weighted move
        makeMove(tempBoard, chosenMove, currentPlayer);

        if (checkWin(tempBoard, currentPlayer)) return currentPlayer;
        currentPlayer = 3 - currentPlayer;
    }
}


void backpropagate(Node* node, int result) {
    while (node) {
        node->visits++;
        if (node->player == result) {
            node->wins++;
        }
        node = node->parent;
    }
}

bool isThreat(vector<vector<int>>& board, int player) {
    for (int move : getValidMoves(board)) {
        vector<vector<int>> tempBoard = board;
        makeMove(tempBoard, move, player);
        if (checkWin(tempBoard, player)) {
            return true; // This move creates a winning threat
        }
    }
    return false;
}

