//
//  Node.cpp
//  finalsubmissionalgo
//
//  Created by Ahmed Wael
//

#include <iostream>
#include <vector>
#include "Board.h"
#include "Node.h"

using namespace std;

Node::Node(vector<vector<int>> boardState, int currentPlayer, Node* parentNode) :
board(boardState), player(currentPlayer), parent(parentNode) {}

Node::~Node() {
    for (auto child : children) delete child;
}
