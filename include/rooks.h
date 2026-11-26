#pragma once
#include <vector>
#include "types.h"

std::vector<uint64_t> CalculateOffsetsForRook(uint64_t fieldBitmap);

std::vector<Move> CalculateMovesForRooks(uint64_t bishopsBitmap, Board& board);