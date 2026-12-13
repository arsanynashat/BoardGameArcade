#pragma once
 
#include "BoardGame_Framework.h" // Your bgf header
#include "XO_Game.h"

class MemoryXOBoard : public XOBoard {
public:
    MemoryXOBoard();

    std::vector<std::vector<char>> get_display_matrix() const override;
};

