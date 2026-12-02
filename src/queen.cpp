#include "vector_operations.h"
#include <vector>
#include "types.h"

std::vector<uint64_t> CalculateOffsetsForQueen(uint64_t fieldBitmap){
    std::vector<uint64_t> offsets = {
        fieldBitmap >> 1, // left 
        fieldBitmap << 1, // right
        fieldBitmap << 8, // up
        fieldBitmap >> 8, // down
        fieldBitmap << 9, // right up
        fieldBitmap >> 7, // right down
        fieldBitmap << 7, // left up
        fieldBitmap >> 9 // left down
    };
    return offsets;
}

std::vector<Move> CalculateMovesForQueens(uint64_t queensBitmap, Board& board){
    uint64_t friendlyFigures;
    uint64_t oppositeFigures;
    if (queensBitmap & board.whiteFigures){
        friendlyFigures = board.whiteFigures;
        oppositeFigures = board.blackFigures;
    } else {
        friendlyFigures = board.blackFigures;
        oppositeFigures = board.whiteFigures;
    }
    std::vector<Move> legalMoves;

    uint64_t firstQueenIndex = __builtin_ctzll(queensBitmap);
    uint64_t firstQueenBitmap = bit << firstQueenIndex;
    queensBitmap = queensBitmap & ~firstQueenBitmap;

    while(queensBitmap){
        std::vector<uint64_t> offsets = CalculateOffsetsForQueen(firstQueenBitmap);
        for(size_t i = 0; i < offsets.size(); i++){
            uint64_t fileToExclude = 0;
            if(i == 1 | i == 4 | i == 5){fileToExclude = fileA;}
            if(i == 0 | i == 6 | i == 7){fileToExclude = fileH;}
            for(int j = 0; j<8; j++){
                if(!(offsets[i] & friendlyFigures) && (offsets[i] & ~fileToExclude)){
                    if (!(offsets[i] & oppositeFigures))
                    {
                        PushMoveToVector(firstQueenBitmap, offsets[i], legalMoves);
                        offsets[i] = CalculateOffsetsForQueen(offsets[i])[i];
                    } else {
                        PushMoveToVector(firstQueenBitmap, offsets[i], legalMoves);
                        offsets[i] = 0;
                        break;
                    }   
                } else {
                    break;
                }
            }
        }
    }

    return legalMoves;
}
