#pragma once
#include <vector>
#include "types.h"

std::vector<uint64_t> CalculateOffsetsForQueen(uint64_t fieldBitmap);

std::vector<Move> CalculateMovesForQueens(uint64_t queenBitmap, Board& board);