// board.h
#pragma once
#include "defs.h"

class Board {
public:
    int pieces[120];
    int turn;
    int half_moves;
    
    // Arrays converting indices quickly between 120-square and 64-square systems
    static int Sq120ToSq64[120];
    static int Sq64ToSq120[64];

    Board();
    void reset_board();
    bool make_move(Move move);
    void unmake_move(Move move);
    void print_board() const;
    void generate_moves(MoveList& list) const;
};