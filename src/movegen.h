#ifndef MOVEGEN
#define MOVEGEN

#include "position.h"
#include <cstdint>
#include <vector>

namespace MoveGeneration {
std::vector<std::uint16_t> generateWhitePawnMoves(const Position &position);
std::vector<std::uint16_t> generateBlackPawnMoves(const Position &position);
std::vector<std::uint16_t> generateKnightMoves(const Position &position);
std::vector<std::uint16_t> generateBishopMoves(const Position &position);
std::vector<std::uint16_t> generateRookMoves(const Position &position);
std::vector<std::uint16_t> generateQueenMoves(const Position &position);
std::vector<std::uint16_t> generateKingMoves(const Position &position);
} // namespace MoveGeneration

#endif