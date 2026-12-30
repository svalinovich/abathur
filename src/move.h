#ifndef MOVE_H
#define MOVE_H

#include "position.h"
#include <cstdint>
#include <string_view>
#include <vector>

// move => [ special = 2 bits | promotion = 2 bits | to = 6 bits | from = 6 bits ]
namespace MoveFlags {
enum Special { nothing, castling, enPassant, promotion };
enum Promotion { knight, bishop, rook, queen };
} // namespace MoveFlags

namespace Move {
// move => [ special = 2 bits | promotion = 2 bits | to = 6 bits | from = 6 bits ]
namespace Flags {
enum Special { nothing, castling, enPassant, promotion };
enum Promotion { knight, bishop, rook, queen };
} // namespace Flags

std::uint16_t stringToMove(const std::string_view &stringInput);
std::string_view moveToString(const std::uint16_t &move);
void makeMove(Position &position, const std::uint16_t move);
std::vector<std::uint16_t> generateMoves(const Position &position, std::uint64_t piece);
bool isLegal(const Position &position, const std::uint16_t move);
} // namespace Move

#endif
