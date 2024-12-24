//
//  Minimax.h
//  finalsubmissionalgo
//
//  Created by Ahmed Wael
//

#ifndef Minimax_H
#define Minimax_H

#include <iostream>
#include <vector>

using namespace std;

int minimax(vector<vector<int>>& board, int depth, bool isMaximizing, int alpha, int beta);
int evaluateBoard(const vector<vector<int>>& board, int player);
bool isTerminalNode(const vector<vector<int>>& board);
int getBestMove(vector<vector<int>>& board, int player);

#endif
