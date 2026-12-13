#include "Memory_Game.h"
#include "XO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>


MemoryXOBoard::MemoryXOBoard():XOBoard(){
}
std::vector<std::vector<char>> MemoryXOBoard::get_display_matrix() const {
    std::vector<std::vector<char>>placed(3,std::vector<char>(3,' '));
    for (int x=0;x<3;x++){
        for (int y=0;y<3;y++){
            if (board[x][y]!=' '){
                placed[x][y]='H';
            }
        }
    }
    return placed;
}
