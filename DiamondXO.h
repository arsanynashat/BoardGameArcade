#pragma once
 
#include "BoardGame_Framework.h"

class DiamondXOBoard : public bgf::Board<char>
{
private:
    bool has_line(char symbol, int length, int direction) const;
public:
    DiamondXOBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    static bool is_playable(int row, int col);
};

class DiamondXOMinimaxPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& simulated_board, int depth, bool is_ai_turn) const;

public:
    DiamondXOMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class DiamondXOConsoleUI : public bgf::ConsoleUI<char>
{
private:
    std::shared_ptr<bgf::Player<char>> create_player(const std::string& label, char symbol);

public:

    DiamondXOConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};