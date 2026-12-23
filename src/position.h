#ifndef POSITION_H
#define POSITION_H

#include <cstdint>

enum PieceType {
    whitePawn,
    whiteKnight,
    whiteBishop,
    whiteRook,
    whiteQueen,
    whiteKing,
    blackPawn,
    blackKnight,
    blackBishop,
    blackRook,
    blackQueen,
    blackKing
};

class Position {
  public:
    std::uint64_t m_bitboard[12]{0};
    std::uint64_t m_whiteBitboard{0};
    std::uint64_t m_blackBitboard{0};
    std::uint64_t m_jointBitboard{0};
    bool m_whiteToMove{true};

    Position();
    Position(const std::uint64_t (&bitboard)[12], const bool &whiteToMove);
};

#endif
