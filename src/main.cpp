#include <iostream>

#include "board.h"
#include "move.h"
#include "movegen.h"

int main() {
    std::cout << "Perfection goal that changes. Never stops moving. Can chase, cannot catch."
              << "\n";

    Board board;
    board.printBoard();

    while (true) {
        std::string input;
        std::cin >> input;

        Move::makeMove(board.m_currentPosition, Move::stringToMove(input));
        MoveGeneration::generateKnightMoves(board.m_currentPosition);
        MoveGeneration::generateBishopMoves(board.m_currentPosition);
        MoveGeneration::generateRookMoves(board.m_currentPosition);
        MoveGeneration::generateQueenMoves(board.m_currentPosition);
        MoveGeneration::generateKingMoves(board.m_currentPosition);
        board.printBoard();
    }

    Move::makeMove(board.m_currentPosition, Move::stringToMove("a1c4"));
    Move::makeMove(board.m_currentPosition, Move::stringToMove("h1f5"));
    std::cout << "\n";
    board.printBoard();
    MoveGeneration::generateRookMoves(board.m_currentPosition);

    return 0;
}
