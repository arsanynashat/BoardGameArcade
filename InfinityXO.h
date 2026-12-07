#pragma once
 
#include "BoardGame_Framework.h"
#include <deque>

class InfinityXOBoard : public bgf::Board<char>
{
private:
    std::deque<std::pair<int, int>> history;

public:
    InfinityXOBoard();
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class InfinityXOConsoleUI : public bgf::ConsoleUI<char>
{
private:
    std::shared_ptr<bgf::Player<char>> create_player(const std::string& label, char symbol);

public:

    InfinityXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};