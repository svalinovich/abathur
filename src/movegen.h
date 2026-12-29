#ifndef MOVEGEN
#define MOVEGEN

#include "position.h"
#include <cstdint>
#include <vector>

namespace MoveGen {
std::vector<std::uint16_t> generatePawnMoves(const Position &position);
std::vector<std::uint16_t> generateKnightMoves(const Position &position);
std::vector<std::uint16_t> generateBishopMoves(const Position &position);
std::vector<std::uint16_t> generateRookMoves(const Position &position);
std::vector<std::uint16_t> generateQueenMoves(const Position &position);
std::vector<std::uint16_t> generateKingMoves(const Position &position);
std::vector<std::uint16_t> generateAllMoves(const Position &position);
} // namespace MoveGen

#endif