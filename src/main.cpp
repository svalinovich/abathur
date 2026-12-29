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
        MoveGen::generateKnightMoves(board.m_currentPosition);
        MoveGen::generateBishopMoves(board.m_currentPosition);
        MoveGen::generateRookMoves(board.m_currentPosition);
        MoveGen::generateQueenMoves(board.m_currentPosition);
        MoveGen::generateKingMoves(board.m_currentPosition);
        board.printBoard();
    }

    return 0;
}
