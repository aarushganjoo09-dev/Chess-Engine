// search.h
#pragma once
#include "board.h"

class Search {
public:
    int nodes_visited;
    Move best_move_found;

    Search() : nodes_visited(0), best_move_found{0,0,0,0} {}
    int evaluate(const Board& board);
    int alpha_beta(Board& board, int depth, int alpha, int beta);
};