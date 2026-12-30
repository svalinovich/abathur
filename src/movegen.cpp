#include "movegen.h"
#include "move.h"
#include <iostream>

namespace {
// knight attacks mask around square 18 because it's the first square for all attacks
constexpr std::uint64_t KNIGHT_ATTACKS = 0x0000000A1100110AULL;
constexpr std::uint64_t NOT_AB_FILE = 0xFCFCFCFCFCFCFCFCULL; // all squares are ones except A and B files
constexpr std::uint64_t NOT_GH_FILE = 0x3F3F3F3F3F3F3F3FULL; // all squares are ones except G and H files

// king moves mask centered around square 9, castling not included
constexpr std::uint64_t KING_MOVES_MASK = 0x0000000000070507ULL;
constexpr std::uint64_t NOT_A_FILE = 0xFEFEFEFEFEFEFEFEULL; // all squares are ones except A
constexpr std::uint64_t NOT_H_FILE = 0x7F7F7F7F7F7F7F7FULL; // all squares are ones except H
} // namespace

std::vector<std::uint16_t> MoveGen::generatePawnMoves(const Position &position) {
    std::vector<std::uint16_t> generatedMoves{};
    std::uint64_t pawnBitboard =
        position.m_whiteToMove ? position.m_bitboard[PieceType::whitePawn] : position.m_bitboard[PieceType::blackPawn];

    while (pawnBitboard) {
        std::uint16_t pawnPosition{static_cast<std::uint8_t>(std::countr_zero(pawnBitboard))};

        // double step
        if (((pawnPosition / 8) == 1 && position.m_whiteToMove) ||
            ((pawnPosition / 8) == 6) && !position.m_whiteToMove) {
            // if pawn is on the second or seventh rank
            std::uint16_t move{position.m_whiteToMove ? (pawnPosition + 16) : (pawnPosition - 16)};
            move <<= 6;
            move |= pawnPosition;
        }

        if (((pawnPosition / 8) == 1 && !position.m_whiteToMove) ||
            ((pawnPosition / 8) == 6) && position.m_whiteToMove) {
            std::uint16_t move{position.m_whiteToMove ? (pawnPosition + 8) : (pawnPosition - 8)};
            move <<= 6;
            move |= pawnPosition;
            move |= Move::Flags::Special::promotion << 12; // pack flags

            // @todo implement promotion here.
        }

        // @todo implement moving forward by one square and capturing pieces.
    }

    return generatedMoves;
};

std::vector<std::uint16_t> MoveGen::generateKnightMoves(const Position &position) {
    std::vector<std::uint16_t> generatedMoves{};
    std::uint64_t knightBitboard = position.m_whiteToMove ? position.m_bitboard[PieceType::whiteKnight]
                                                          : position.m_bitboard[PieceType::blackKnight];

    while (knightBitboard) {
        std::uint16_t knightPosition{static_cast<std::uint8_t>(std::countr_zero(knightBitboard))};
        std::uint64_t attacks =
            knightPosition > 18 ? (KNIGHT_ATTACKS << (knightPosition - 18)) : (KNIGHT_ATTACKS >> (18 - knightPosition));
        int file = knightPosition % 8;

        // preventing wrapping across files when shifting knight attacks mask
        if (file < 2) {
            attacks &= NOT_GH_FILE;
        } else if (file > 5) {
            attacks &= NOT_AB_FILE;
        }

        while (attacks) {
            std::uint16_t attackPosition{static_cast<std::uint8_t>(std::countr_zero(attacks))};
            attacks ^= 0x1ULL << attackPosition;
            attackPosition <<= 6;
            attackPosition |= knightPosition;
            generatedMoves.push_back(attackPosition);
        }

        knightBitboard ^= 0x1ULL << knightPosition;
    }

    return generatedMoves;
}

std::vector<std::uint16_t> MoveGen::generateBishopMoves(const Position &position) {
    std::vector<std::uint16_t> generatedMoves{};
    std::uint64_t bishopBitboard = position.m_whiteToMove ? position.m_bitboard[PieceType::whiteBishop]
                                                          : position.m_bitboard[PieceType::blackBishop];

    while (bishopBitboard) {
        std::uint16_t bishopPosition{static_cast<std::uint8_t>(std::countr_zero(bishopBitboard))};
        int file = bishopPosition % 8;
        int rank = bishopPosition / 8;

        // northeast moves
        for (auto i{1}; std::min(7 - rank, 7 - file); ++i) {
            std::uint64_t mask = 0x1ULL << (bishopPosition + i * 9);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
        for (auto i{1}; i < std::min(rank, 7 - file); ++i) {
            std::uint64_t mask = 0x1ULL << (bishopPosition - i * 7);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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

std::vector<std::uint16_t> MoveGen::generateRookMoves(const Position &position) {
    std::vector<std::uint16_t> generatedMoves{};
    std::uint64_t rookBitboard =
        position.m_whiteToMove ? position.m_bitboard[PieceType::whiteRook] : position.m_bitboard[PieceType::blackRook];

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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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

std::vector<std::uint16_t> MoveGen::generateQueenMoves(const Position &position) {
    std::vector<std::uint16_t> generatedMoves{};
    std::uint64_t queenBitboard = position.m_whiteToMove ? position.m_bitboard[PieceType::whiteQueen]
                                                         : position.m_bitboard[PieceType::blackQueen];

    while (queenBitboard) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
        for (auto i{1}; std::min(7 - rank, 7 - file); ++i) {
            std::uint64_t mask = 0x1ULL << (queenPosition + i * 9);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
        for (auto i{1}; i < std::min(rank, 7 - file); ++i) {
            std::uint64_t mask = 0x1ULL << (queenPosition - i * 7);

            if (position.m_jointBitboard & mask) {
                // if a square is occupied

                if (position.m_whiteToMove && (position.m_whiteBitboard & mask)) {
                    // if white's turn and its piece occupies the square
                    break;
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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
                } else if (!position.m_whiteToMove && (position.m_blackBitboard & mask)) {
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

/**
 * @brief Generates pseudolegal king moves.
 *
 * @details King move generation using a bitmask of all squares around the king. The first square where all 8 squares
 * are theoretically available is square 9, so that is used for the mask. The mask is then centered around the king. If
 * the king is on A or H files, file clipping is prevented using NOT_A_FILE or NOT_H_FILE.
 *
 * @todo Castling.
 *
 * @param position Current position.
 * @return std::vector<std::uint16_t> Vector of possible moves.
 */

std::vector<std::uint16_t> MoveGen::generateKingMoves(const Position &position) {
    std::vector<std::uint16_t> generatedMoves{};
    std::uint64_t kingBitboard =
        position.m_whiteToMove ? position.m_bitboard[PieceType::whiteKing] : position.m_bitboard[PieceType::blackKing];
    std::uint16_t kingPosition{static_cast<std::uint8_t>(std::countr_zero(kingBitboard))};
    std::uint64_t moves =
        (kingPosition > 9) ? (KING_MOVES_MASK << (kingPosition - 9)) : ((KING_MOVES_MASK >> (9 - kingPosition)));

    if (kingPosition % 8 == 0)
        moves &= NOT_H_FILE; // if king is on A file, prevent attacks from clipping to H file
    if (kingPosition % 8 == 7)
        moves &= NOT_A_FILE; // if king is on H file, prevent attacks from clipping to A file

    moves &=
        position.m_whiteToMove ? ~position.m_whiteBitboard : ~position.m_blackBitboard; // clearing friendly-fire moves

    while (moves) {
        std::uint16_t move{static_cast<std::uint8_t>(std::countr_zero(moves))};
        moves ^= 0x1ULL << move;
        std::cout << move << std::endl;
        move <<= 6;
        move |= kingBitboard;

        generatedMoves.push_back(move);
    }

    return generatedMoves;
};

std::vector<std::uint16_t> MoveGen::generateAllMoves(const Position &position) {
    std::vector<std::uint16_t> pawnMoves = generatePawnMoves(position);
    std::vector<std::uint16_t> knightMoves = generateKnightMoves(position);
    std::vector<std::uint16_t> bishopMoves = generateBishopMoves(position);
    std::vector<std::uint16_t> rookMoves = generateRookMoves(position);
    std::vector<std::uint16_t> queenMoves = generateQueenMoves(position);
    std::vector<std::uint16_t> kingMoves = generateKingMoves(position);

    std::vector<std::uint16_t> allMoves;
    allMoves.reserve(pawnMoves.size() + knightMoves.size() + bishopMoves.size() + rookMoves.size() + queenMoves.size() +
                     kingMoves.size());

    allMoves.insert(allMoves.end(), pawnMoves.begin(), pawnMoves.end());
    allMoves.insert(allMoves.end(), knightMoves.begin(), knightMoves.end());
    allMoves.insert(allMoves.end(), bishopMoves.begin(), bishopMoves.end());
    allMoves.insert(allMoves.end(), rookMoves.begin(), rookMoves.end());
    allMoves.insert(allMoves.end(), queenMoves.begin(), queenMoves.end());
    allMoves.insert(allMoves.end(), kingMoves.begin(), kingMoves.end());

    return allMoves;
}