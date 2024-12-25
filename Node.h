//
//  Node.h
//  finalsubmissionalgo
//
//  Created by Ahmed Wael
//

#ifndef Node_H
#define Node_H

#include <iostream>
#include <vector>

using namespace std;

struct Node {
    vector<vector<int>> board;
    vector<Node*> children;
    int player; // Current player for this node
    int wins = 0;
    int visits = 0;
    Node* parent = nullptr;

    Node(vector<vector<int>> boardState, int currentPlayer, Node* parentNode);
    ~Node();
};

#endif

