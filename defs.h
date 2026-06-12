#pragma once
#include <cstdint>

enum EPiece { EMPTY, wP, wN, wB, wR, wQ, wK, bP, bN, bB, bR, bQ, bK };
enum EColor { WHITE, BLACK, BOTH };
enum ESquare {
    A1 = 21, B1, C1, D1, E1, F1, G1, H1,
    A2 = 31, B2, C2, D2, E2, F2, G2, H2,
    A3 = 41, B3, C3, D3, E3, F3, G3, H3,
    A4 = 51, B4, C4, D4, E4, F4, G4, H4,
    A5 = 61, B5, C5, D5, E5, F5, G5, H5,
    A6 = 71, B6, C6, D6, E6, F6, G6, H6,
    A7 = 81, B7, C7, D7, E7, F7, G7, H7,
    A8 = 91, B8, C8, D8, E8, F8, G8, H8, NO_SQ = 99
};

// We use a 120-square array padding strategy (10x12 grid).
// This creates an "off-board" border so pieces don't wrap around edges.
enum { OFFBOARD = 100 };

struct Move {
    int from;
    int to;
    int captured;
    int promoted;
};

struct MoveList {
    Move moves[256];
    int count = 0;
};