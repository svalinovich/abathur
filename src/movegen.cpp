#include "movegen.h"
#include <iostream>

// std::vector<std::uint16_t> MoveGeneration::generatePawnMoves(const Position &position);
// std::vector<std::uint16_t> MoveGeneration::generateKnightMoves(const Position &position);

std::vector<std::uint16_t> MoveGeneration::generateBishopMoves(const Position &position) {
    std::vector<std::uint16_t> generatedMoves{};
    std::uint64_t bishopBitboard = position.m_whiteToMove ? position.m_bitboard[PieceType::whiteBishop] : position.m_bitboard[PieceType::blackBishop];

    while (bishopBitboard) {
        std::uint16_t bishopPosition{static_cast<std::uint8_t>(std::countr_zero(bishopBitboard))};
        int file = bishopPosition % 8;
        int rank = bishopPosition / 8;

        // northeast moves
        for (auto i{1}; std::min(7 - rank , 7 - file); ++i) {
            std::uint64_t mask = 0x1ULL << (bishopPosition + i * 9);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (bishopPosition + i * 9) << 6;
                move |= bishopPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (bishopPosition + i * 9) << 6;
            move |= bishopPosition;
            
            generatedMoves.push_back(move);
        }

        // southeast moves
        for (auto i{1}; i < std::min(rank , 7 - file); ++i) {
            std::uint64_t mask = 0x1ULL << (bishopPosition - i * 7);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (bishopPosition - i * 7) << 6;
                move |= bishopPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (bishopPosition - i * 7) << 6;
            move |= bishopPosition;
            
            generatedMoves.push_back(move);
        }

        // southwest moves
        for (auto i{1}; i < std::min(rank, file); ++i) {
            std::uint64_t mask = 0x1ULL << (bishopPosition - i * 9);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (bishopPosition - i * 9) << 6;
                move |= bishopPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (bishopPosition - i * 9) << 6;
            move |= bishopPosition;
            
            generatedMoves.push_back(move);
        }

        // northwest moves
        for (auto i{1}; i < std::min(7 - rank, file); ++i) {
            std::uint64_t mask = 0x1ULL << (bishopPosition + i * 7);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (bishopPosition + i * 7) << 6;
                move |= bishopPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (bishopPosition + i * 7) << 6;
            move |= bishopPosition;
            
            generatedMoves.push_back(move);
        }

        bishopBitboard ^= 0x1ULL << bishopPosition;
    }

    return generatedMoves;
}

std::vector<std::uint16_t> MoveGeneration::generateRookMoves(const Position &position) {
    std::vector<std::uint16_t> generatedMoves{};
    std::uint64_t rookBitboard = position.m_whiteToMove ? position.m_bitboard[PieceType::whiteRook] : position.m_bitboard[PieceType::blackRook];

    while (rookBitboard) {
        std::uint16_t rookPosition{static_cast<std::uint8_t>(std::countr_zero(rookBitboard))};

        // north moves
        for (auto i{1}; rookPosition + i * 8 < 64; ++i) {
            std::uint64_t mask = 0x1ULL << (rookPosition + i * 8);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (rookPosition + i * 8) << 6;
                move |= rookPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (rookPosition + i * 8) << 6;
            move |= rookPosition;
            
            generatedMoves.push_back(move);
        }

        // east moves
        for (auto i{1}; (rookPosition + i) % 8 != 0; ++i) {
            std::uint64_t mask = 0x1ULL << (rookPosition + i);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (rookPosition + i) << 6;
                move |= rookPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (rookPosition + i) << 6;
            move |= rookPosition;
            
            generatedMoves.push_back(move);
        }

        // south moves
        for (auto i{1}; rookPosition - i * 8 > 0; ++i) {
            std::uint64_t mask = 0x1ULL << (rookPosition - i * 8);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (rookPosition - i * 8) << 6;
                move |= rookPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (rookPosition - i * 8) << 6;
            move |= rookPosition;
            
            generatedMoves.push_back(move);
        }

        // west moves
        for (auto i{1}; (rookPosition - i) % 8 != 7; ++i) {
            std::uint64_t mask = 0x1ULL << (rookPosition - i);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (rookPosition - i) << 6;
                move |= rookPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (rookPosition - i) << 6;
            move |= rookPosition;
            
            generatedMoves.push_back(move);
        }

        rookBitboard ^= 0x1ULL << rookPosition;
    }

    // TODO: send flags for castling

    return generatedMoves;
};

std::vector<std::uint16_t> MoveGeneration::generateQueenMoves(const Position &position){
    std::vector<std::uint16_t> generatedMoves{};
    std::uint64_t queenBitboard = position.m_whiteToMove ? position.m_bitboard[PieceType::whiteQueen] : position.m_bitboard[PieceType::blackQueen];

    while (queenBitboard)
    {
        std::uint16_t queenPosition{static_cast<std::uint8_t>(std::countr_zero(queenBitboard))};
        int file = queenPosition % 8;
        int rank = queenPosition / 8;

        // north moves
        for (auto i{1}; queenPosition + i * 8 < 64; ++i) {
            std::uint64_t mask = 0x1ULL << (queenPosition + i * 8);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (queenPosition + i * 8) << 6;
                move |= queenPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (queenPosition + i * 8) << 6;
            move |= queenPosition;
            
            generatedMoves.push_back(move);
        }

        // northeast moves
        for (auto i{1}; std::min(7 - rank , 7 - file); ++i) {
            std::uint64_t mask = 0x1ULL << (queenPosition + i * 9);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (queenPosition + i * 9) << 6;
                move |= queenPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (queenPosition + i * 9) << 6;
            move |= queenPosition;
            
            generatedMoves.push_back(move);
        }

        // east moves
        for (auto i{1}; (queenPosition + i) % 8 != 0; ++i) {
            std::uint64_t mask = 0x1ULL << (queenPosition + i);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (queenPosition + i) << 6;
                move |= queenPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (queenPosition + i) << 6;
            move |= queenPosition;
            
            generatedMoves.push_back(move);
        }

        // southeast moves
        for (auto i{1}; i < std::min(rank , 7 - file); ++i) {
            std::uint64_t mask = 0x1ULL << (queenPosition - i * 7);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (queenPosition - i * 7) << 6;
                move |= queenPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (queenPosition - i * 7) << 6;
            move |= queenPosition;
            
            generatedMoves.push_back(move);
        }

        // south moves
        for (auto i{1}; queenPosition - i * 8 > 0; ++i) {
            std::uint64_t mask = 0x1ULL << (queenPosition - i * 8);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (queenPosition - i * 8) << 6;
                move |= queenPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (queenPosition - i * 8) << 6;
            move |= queenPosition;
            
            generatedMoves.push_back(move);
        }

        // southwest moves
        for (auto i{1}; i < std::min(rank, file); ++i) {
            std::uint64_t mask = 0x1ULL << (queenPosition - i * 9);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (queenPosition - i * 9) << 6;
                move |= queenPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (queenPosition - i * 9) << 6;
            move |= queenPosition;
            
            generatedMoves.push_back(move);
        }

        // west moves
        for (auto i{1}; (queenPosition - i) % 8 != 7; ++i) {
            std::uint64_t mask = 0x1ULL << (queenPosition - i);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (queenPosition - i) << 6;
                move |= queenPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (queenPosition - i) << 6;
            move |= queenPosition;
            
            generatedMoves.push_back(move);
        }

        // northwest moves
        for (auto i{1}; i < std::min(7 - rank, file); ++i) {
            std::uint64_t mask = 0x1ULL << (queenPosition + i * 7);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied 

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                }
                else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
                    // if black's turn and its piece occupies the square
                    break;
                }

                std::uint16_t move = (queenPosition + i * 7) << 6;
                move |= queenPosition;
                generatedMoves.push_back(move);

                break;
            }

            std::uint16_t move = (queenPosition + i * 7) << 6;
            move |= queenPosition;
            
            generatedMoves.push_back(move);
        }

        queenBitboard ^= 0x1ULL << queenPosition;
    }

    return generatedMoves;
}

// std::vector<std::uint16_t> MoveGeneration::generateKingMoves(const Position &position) {
//     std::vector<std::uint16_t> generatedMoves{};



//     return generatedMoves;
// };