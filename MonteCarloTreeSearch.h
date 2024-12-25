//
//  MonteCarloTreeSearch.h
//  finalsubmissionalgo
//
//  Created by Ahmed Wael
//

#ifndef MonteCarloTreeSearch_H
#define MonteCarloTreeSearch_H

#include <iostream>
#include <vector>
#include "Node.h"

using namespace std;

const int SIMULATIONS = 5000; // Number of simulations per move
const double EXPLORATION_CONSTANT = 1.414;

int monteCarloTreeSearch(vector<vector<int>>& board, int player);
Node* selectNode(Node* node);
void expandNode(Node* node);
int simulateRandomPlayout(Node* node);
void backpropagate(Node* node, int result);
bool isThreat(vector<vector<int>>& board, int player);

#endif
