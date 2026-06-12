// search.cpp
#include "search.h"

// Basic evaluation array using material point values
const int piece_values[] = { 0, 100, 320, 330, 500, 900, 20000, -100, -320, -330, -500, -900, -20000 };

int Search::evaluate(const Board& board) {
    int score = 0;
    for (int i = 0; i < 64; ++i) {
        int sq = Board::Sq64ToSq120[i];
        if (board.pieces[sq] != EMPTY && board.pieces[sq] != OFFBOARD) {
            score += piece_values[board.pieces[sq]];
        }
    }
    return score;
}

int Search::alpha_beta(Board& board, int depth, int alpha, int beta) {
    nodes_visited++;
    if (depth == 0) {
        // Evaluate perspective from side to move
        return (board.turn == WHITE) ? evaluate(board) : -evaluate(board);
    }

    MoveList list;
    board.generate_moves(list);

    if (list.count == 0) return 0; // Checkmate / Draw handling stub

    int best_score = -30000;
    Move local_best = {0,0,0,0};

    for (int i = 0; i < list.count; ++i) {
        board.make_move(list.moves[i]);
        
        // Note the negative sign: alpha-beta negamax flip
        int score = -alpha_beta(board, depth - 1, -beta, -alpha);
        
        board.unmake_move(list.moves[i]);

        if (score >= beta) return beta; // Cutoff
        if (score > alpha) {
            alpha = score;
            local_best = list.moves[i];
        }
    }
    
    best_move_found = local_best;
    return alpha;
}