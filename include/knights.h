#pragma once
#include <vector>
#include "types.h"

std::vector<Move> CalculateMovesForKnights(uint64_t knightsBitmap, Board& board);
