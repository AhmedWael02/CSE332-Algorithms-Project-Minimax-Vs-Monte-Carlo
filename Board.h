//
//  Board.h
//  finalsubmissionalgo
//
//  Created by Ahmed Wael
//

#ifndef Board_H
#define Board_H

#include <iostream>
#include <vector>

using namespace std;

// Constants
const int ROWS = 6;
const int COLUMNS = 7;

void initializeBoard(vector<vector<int>>& board);
void printBoard(const vector<vector<int>>& board);
bool isValidMove(const vector<vector<int>>& board, int column);
bool makeMove(vector<vector<int>>& board, int column, int player);
bool checkWin(const vector<vector<int>>& board, int player);
bool isDraw(const vector<vector<int>>& board);
vector<int> getValidMoves(const vector<vector<int>>& board);

#endif

