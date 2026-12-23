#include "movegen.h"
#include <iostream>

// std::vector<std::uint16_t> generatePawnMoves(const Position &position);
// std::vector<std::uint16_t> generateKnightMoves(const Position &position);
// std::vector<std::uint16_t> generateBishopMoves(const Position &position);

std::vector<std::uint16_t> MoveGeneration::generateRookMoves(const Position &position) {
    std::vector<std::uint16_t> generatedMoves{};
    std::uint64_t rookBitboard = position.m_whiteToMove ? position.m_bitboard[PieceType::whiteRook] : position.m_bitboard[PieceType::blackRook];

    while (rookBitboard) {
        std::uint16_t rookPosition{static_cast<std::uint8_t>(std::countr_zero(rookBitboard))};

        // north moves
        for (auto i{1}; rookPosition + i * 8 < 64; ++i) {
            std::uint64_t mask = 0x1ULL << (rookPosition + i * 8);
            // printf("%lu", mask);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 
                // printf("HERE");

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }

                if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }
            }

            std::uint16_t move = (rookPosition + i * 8) << 6;
            move |= rookPosition;
            
            generatedMoves.push_back(move);
            // std::cout << "START " <<  static_cast<int>(rookPosition) << " " << static_cast<int>((rookPosition + i * 8)) << " " << generatedMoves[0] << " " << generatedMoves.size() << std::endl;
        }
        break;
    }
    

    return generatedMoves;
};


// std::vector<std::uint16_t> generateQueenMoves(const Position &position){
//     std::vector<std::uint16_t> generatedMoves{};
//     std::uint64_t queenBitboard = position.m_whiteToMove ? position.m_bitboard[PieceType::whiteQueen] : position.m_bitboard[PieceType::blackQueen];

//     while (queenBitboard)
//     {
//         std::uint16_t move{0};

//         // TODO: use bishop and rook moves, combine them

//         std::uint16_t from{std::countr_zero(queenBitboard)};
//         move <<= 6;
//         move |= from;

//         generatedMoves.push_back(move);

//     }

//     return generatedMoves;
// }

// std::vector<std::uint16_t> generateKingMoves(const Position &position) {
//     std::vector<std::uint16_t> generatedMoves{};



//     return generatedMoves;
// };