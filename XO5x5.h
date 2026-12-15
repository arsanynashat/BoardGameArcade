#pragma once
 
#include "BoardGame_Framework.h"

class XO5x5Board : public bgf::Board<char>
{
private:
    int count_x = 0, count_o = 0;
public:
    XO5x5Board();
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class XO5x5ConsoleUI : public bgf::ConsoleUI<char>
{
private:
    std::shared_ptr<bgf::Player<char>> create_player(const std::string& label, char symbol);

public:

    XO5x5ConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
