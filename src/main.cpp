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
#include "queen.h"

int main(){
    Board board;
    DisplayChessboard(board);

    
    std::vector<Move> legalMoves = CalculateMovesForQueens(board.customFigure, board);
    DisplayMovesVector(legalMoves);


    getchar();getchar();
    return 0;
}