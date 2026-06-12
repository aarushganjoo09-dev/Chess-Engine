// main.cpp
#include "defs.h"
#include "board.h"
#include "search.h"
#include <iostream>
#include <string>

// A helper function that converts our internal 120-square index numbers 
// into readable chess notation strings (e.g., 22 becomes "b1")
std::string square_to_notation(int sq) {
    if (sq < 21 || sq > 98 || sq % 10 == 0 || sq % 10 == 9) {
        return "none";
    }
    
    int file = (sq % 10) - 1; // Extracts the column (0 = a, 1 = b...)
    int rank = (sq / 10) - 2; // Extracts the row (0 = 1st rank, 1 = 2nd rank...)
    
    char file_char = 'a' + file;
    char rank_char = '1' + rank;
    
    std::string result = "";
    result += file_char;
    result += rank_char;
    return result;
}

int main() {
    // 1. Create instances of our Board and Search classes
    Board board;
    Search engine;

    std::cout << "--- Custom C++ Chess Engine Initialized ---" << std::endl;
    
    // 2. Print out the initial setup of the game board to the terminal
    board.print_board();

    std::cout << "Calculating best move (Depth 3)..." << std::endl;
    
    // 3. Kick off the Alpha-Beta Negamax search tree at depth 3.
    // -30000 and 30000 represent negative and positive infinity bounds.
    int score = engine.alpha_beta(board, 3, -30000, 30000);

    // 4. Output the results of the calculation
    std::cout << "Search complete." << std::endl;
    std::cout << "Nodes Analyzed: " << engine.nodes_visited << std::endl;
    std::cout << "Engine Evaluation Score: " << score << std::endl;
    
    // 5. Convert the optimal raw move indices into human coordinates
    std::string from_square = square_to_notation(engine.best_move_found.from);
    std::string to_square = square_to_notation(engine.best_move_found.to);

    std::cout << "Suggested Move: " << from_square << " to " << to_square << std::endl;

    return 0;
}