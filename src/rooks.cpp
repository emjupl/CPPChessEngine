#include "vector_operations.h"
#include <vector>
#include "types.h"

std::vector<uint64_t> CalculateOffsetsForRook(uint64_t fieldBitmap){
    std::vector<uint64_t> offsets = {
        fieldBitmap >> 1, // left 
        fieldBitmap << 1, // right
        fieldBitmap << 8, // up
        fieldBitmap >> 8 // down
    };
    return offsets;
}

std::vector<Move> CalculateMovesForRooks(uint64_t rooksBitmap, Board& board){
    uint64_t friendlyFigures;
    uint64_t oppositeFigures;
    if (rooksBitmap & board.whiteFigures){
        friendlyFigures = board.whiteFigures;
        oppositeFigures = board.blackFigures;
    } else {
        friendlyFigures = board.blackFigures;
        oppositeFigures = board.whiteFigures;
    }
    std::vector<Move> legalMoves;

    while(rooksBitmap){
        uint64_t firstRookIndex = __builtin_ctzll(rooksBitmap);
        uint64_t firstRookBitmap = bit << firstRookIndex;
        rooksBitmap = rooksBitmap & ~firstRookBitmap;

        std::vector<uint64_t> offsets = CalculateOffsetsForRook(firstRookBitmap);

        for(int i = 0; i < offsets.size(); i++){
            uint64_t fileToExclude = 0;
            if(i == 1){fileToExclude = fileA;}
            if(i == 0){fileToExclude = fileH;}
            for(int j = 0; j<8; j++){
                if(!(offsets[i] & friendlyFigures) && (offsets[i] & ~fileToExclude)){
                    if (!(offsets[i] & oppositeFigures))
                    {
                        PushMoveToVector(firstRookBitmap, offsets[i], legalMoves);
                        offsets[i] = CalculateOffsetsForRook(offsets[i])[i];
                    } else {
                        PushMoveToVector(firstRookBitmap, offsets[i], legalMoves);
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
