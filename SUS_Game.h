#pragma once
#include "XO_Game.h"



class SUSBoard : public XOBoard{
    private:
        int scoreS=0;
        int scoreU=0;
    public:
        SUSBoard();
        bool update_board(const bgf::Move<char> &move) override;
        bool is_lose(const bgf::Player<char> &player) const override;
        bool is_draw(const bgf::Player<char> &player) const override;
        bool is_win(const bgf::Player<char> &player) const override;
        int count_sus(int x,int y)const;
};  

class SUSConsoleUI : public XOConsoleUI{
    public:
        SUSConsoleUI();
        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};