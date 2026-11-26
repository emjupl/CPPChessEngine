#pragma once
#include <vector>
#include "types.h"

std::vector<uint64_t> CalculateOffsetsForBishop(uint64_t fieldBitmap);

std::vector<Move> CalculateMovesForBishops(uint64_t bishopsBitmap, Board& board);