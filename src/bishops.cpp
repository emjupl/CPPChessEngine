#include "vector_operations.h"
#include <vector>
#include "types.h"
#include <iostream>

std::vector<uint64_t> CalculateOffsetsForBishop(uint64_t fieldBitmap){
    std::vector<uint64_t> offsets = {
        fieldBitmap << 9, // right up
        fieldBitmap >> 7, // right down
        fieldBitmap << 7, // left up
        fieldBitmap >> 9 // left down
    };
    return offsets;
}

std::vector<Move> CalculateMovesForBishops(uint64_t bishopsBitmap, Board& board){
    uint64_t friendlyFigures;
    uint64_t oppositeFigures;
    if (bishopsBitmap & board.whiteFigures){
        friendlyFigures = board.whiteFigures;
        oppositeFigures = board.blackFigures;
    } else {
        friendlyFigures = board.blackFigures;
        oppositeFigures = board.whiteFigures;
    }
    std::vector<Move> legalMoves;

    while(bishopsBitmap){
        uint64_t firstBishopIndex = __builtin_ctzll(bishopsBitmap);
        uint64_t firstBishopBitmap = bit << firstBishopIndex;
        bishopsBitmap = bishopsBitmap & ~firstBishopBitmap;

        std::vector<uint64_t> offsets = CalculateOffsetsForBishop(firstBishopBitmap);

        for(int i = 0; i < offsets.size(); i++){
            uint64_t fileToExclude = fileA; if(i > 1){fileToExclude = fileH;}
            for(int j = 0; j<8; j++){
                if(!(offsets[i] & friendlyFigures) && (offsets[i] & ~fileToExclude)){
                    if (!(offsets[i] & oppositeFigures))
                    {
                        PushMoveToVector(firstBishopBitmap, offsets[i], legalMoves);
                        offsets[i] = CalculateOffsetsForBishop(offsets[i])[i];
                    } else {
                        PushMoveToVector(firstBishopBitmap, offsets[i], legalMoves);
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
