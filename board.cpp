// board.cpp
#include "board.h"
#include <iostream>
#include <string>

int Board::Sq120ToSq64[120];
int Board::Sq64ToSq120[64];

// Global helper to initialize lookup maps once dynamically
struct InitMaps {
    InitMaps() {
        for (int i = 0; i < 120; ++i) Board::Sq120ToSq64[i] = 65;
        for (int i = 0; i < 64; ++i) Board::Sq64ToSq120[i] = NO_SQ;
        int sq64 = 0;
        for (int rank = 0; rank < 8; ++rank) {
            for (int file = 0; file < 8; ++file) {
                int sq120 = (21 + file) + (rank * 10);
                Board::Sq64ToSq120[sq64] = sq120;
                Board::Sq120ToSq64[sq120] = sq64;
                sq64++;
            }
        }
    }
} volatile _initMaps;

Board::Board() { reset_board(); }

void Board::reset_board() {
    for (int i = 0; i < 120; ++i) pieces[i] = OFFBOARD;
    for (int i = 0; i < 64; ++i) pieces[Sq64ToSq120[i]] = EMPTY;

    // Set up standard initial back-ranks
    pieces[A1] = wR; pieces[B1] = wN; pieces[C1] = wB; pieces[D1] = wQ;
    pieces[E1] = wK; pieces[F1] = wB; pieces[G1] = wN; pieces[H1] = wR;
    pieces[A8] = bR; pieces[B8] = bN; pieces[C8] = bB; pieces[D8] = bQ;
    pieces[E8] = bK; pieces[F8] = bB; pieces[G8] = bN; pieces[H8] = bR;
    for (int i = A2; i <= H2; ++i) pieces[i] = wP;
    for (int i = A7; i <= H7; ++i) pieces[i] = bP;

    turn = WHITE;
    half_moves = 0;
}

bool Board::make_move(Move move) {
    pieces[move.to] = pieces[move.from];
    pieces[move.from] = EMPTY;
    turn = (turn == WHITE) ? BLACK : WHITE;
    return true; 
}

void Board::unmake_move(Move move) {
    pieces[move.from] = pieces[move.to];
    pieces[move.to] = move.captured;
    turn = (turn == WHITE) ? BLACK : WHITE;
}

void Board::generate_moves(MoveList& list) const {
    // Basic Pseudo-Legal Move Generator for Knights as an architectural example
    int knight_offsets[8] = { -21, -19, -12, -8, 8, 12, 19, 21 };
    
    for (int sq = 0; sq < 120; ++sq) {
        if (pieces[sq] == OFFBOARD || pieces[sq] == EMPTY) continue;
        
        // Ensure piece matches current turn
        bool is_white_piece = (pieces[sq] >= wP && pieces[sq] <= wK);
        if ((turn == WHITE && !is_white_piece) || (turn == BLACK && is_white_piece)) continue;

        if (pieces[sq] == wN || pieces[sq] == bN) {
            for (int dir : knight_offsets) {
                int target = sq + dir;
                if (pieces[target] == OFFBOARD) continue;
                
                bool target_is_white = (pieces[target] >= wP && pieces[target] <= wK);
                if (pieces[target] == EMPTY || (turn == WHITE && !target_is_white) || (turn == BLACK && target_is_white)) {
                    list.moves[list.count++] = Move{ sq, target, pieces[target], EMPTY };
                }
            }
        }
        // Extension points: Add slider sliding loops (Rook, Bishop) and Pawn logic here...
    }
}

void Board::print_board() const {
    char piece_chars[] = ".PNBRQKpnbrqk";
    std::cout << "\n  +-----------------+\n";
    for (int rank = 7; rank >= 0; --rank) {
        std::cout << rank + 1 << " | ";
        for (int file = 0; file < 8; ++file) {
            int sq = Board::Sq64ToSq120[rank * 8 + file];
            std::cout << piece_chars[pieces[sq]] << " ";
        }
        std::cout << "|\n";
    }
    std::cout << "  +-----------------+\n    a b c d e f g h\n\n";
}