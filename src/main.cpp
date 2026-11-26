#include <iostream>

#include "types.h"
#include "vector_operations.h"
#include "chessboard_operations.h"
#include "captures.h"
#include "whitepawns.h"
#include "knights.h"
#include "blackpawns.h"
#include "bishops.h"
#include "rooks.h"

int main(){
    Board board;
    DisplayChessboard(board);

    
    std::vector<Move> rooksLegalMoves = CalculateMovesForRooks(board.customFigure, board);
    DisplayMovesVector(rooksLegalMoves);

    return 0;
}