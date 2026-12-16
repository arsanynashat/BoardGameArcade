#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <vector>




class NumericalBoard:public bgf::Board<int>{
    private:
        
        std::array<bool,10>used{};
        int last_mover_parity = 0;
    public:
        NumericalBoard();
        bool update_board(const bgf::Move<int>& move) override;
        bool is_win(const bgf::Player<int>& player) const override;
        bool is_draw(const bgf::Player<int>&player) const override;
        std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
        std::vector<int>available_numbers(int marker)const;
        
};  

class NumericalConsoleUI : public bgf::ConsoleUI<int>
{
private:
    std::shared_ptr<bgf::Player<int>> create_player(const std::string& label, int symbol);
public:
    NumericalConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2>
    setup_players() override;

    std::optional<bgf::Move<int>>
    get_human_move(const bgf::Player<int>& player) override;
};
