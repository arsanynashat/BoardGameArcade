#include "SUS_Game.h"
#include <iostream>
#include <limits>


SUSBoard::SUSBoard():bgf::Board<char>(3, 3, BLANK){ 
}


bool SUSBoard::xo_update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool SUSBoard::update_board(const bgf::Move<char> &move){
    bool placed = xo_update_board(move); 
    if (placed){
        int total = count_sus(move.get_x(),move.get_y()); // After each move, we count how many sus's got from it
        if (move.get_symbol()=='S'){
            scoreS +=total;
        }
        else{
            scoreU+=total;
        }
        return true;
    }
    return false;
}
int SUSBoard::count_sus(int x,int y)const{
    int total = 0;
    for (int i =0;i<3;i++){
        if (x==i){ // row check
            if (board[i][0]=='S' && board[i][1]== 'U' && board[i][2] =='S'){
                total +=1;
            }
        }
        if (y==i){ // col check
            if (board[0][i]=='S' && board[1][i]== 'U' && board[2][i] =='S'){
                total +=1;
            }
        }
    }
    if (x==y){
        if (board[0][0]=='S' && board[1][1] =='U'&& board[2][2]=='S') total+=1;
    }
    if (x+y==2){ // Anti-Diagonal
        if (board[0][2]=='S'&& board[1][1]=='U' && board[2][0]=='S') total+=1;
    }
    return total;
}
bool SUSBoard::is_draw(const bgf::Player<char> &player)const {
    char s = player.get_symbol();
    int mine,oponent;
    if (s=='S'){
        mine = scoreS;
        oponent = scoreU;
    }
    else{
        mine = scoreU;
        oponent = scoreS;
    }
    if (n_moves==9){
        if (mine==oponent){
            return true;
        }
    }
    return false;
}
bool SUSBoard::is_win(const bgf::Player<char> &player)const {
    char s = player.get_symbol();
    int mine,oponent;
    if (s=='S'){
        mine = scoreS;
        oponent = scoreU;
    }
    else{
        mine = scoreU;
        oponent = scoreS;
    }
    if (n_moves==9){
        if (mine>oponent){
            return true;
        }
    }
    return false;
}
bool SUSBoard::is_lose(const bgf::Player<char> &player)const {
    char s = player.get_symbol();
    int mine,oponent;
    if (s=='S'){
        mine = scoreS;
        oponent = scoreU;
    }
    else{
        mine = scoreU;
        oponent = scoreS;
    }
    if (n_moves==9){
        if (mine<oponent){
            return true;
        }
    }
    return false;
}


std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

SUSConsoleUI::SUSConsoleUI():bgf::ConsoleUI<char>(3){ 

}
// Copied the prompt_type function to lambda function and removed the Smart Option,
// didn't use the override because the function isn't virtual 
std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto ask_type = [](const std::string& label)->bgf::PlayerType{
            std::cout << "Choose " << label << " type:\n"
                << "1. Human\n"
                << "2. Random Computer\n>";
                int choice = 1;
                while (!(std::cin >> choice) || choice < 1 || choice > 2) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid choice. Enter 1 or 2: ";
                }
                if (choice == 2) return bgf::PlayerType::RANDOM;
                return bgf::PlayerType::HUMAN;
    };
    
    auto create_player = [this,&ask_type](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = ask_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1 (S)", 'S'),
        create_player("Player 2 (U)", 'U')
    };
}


std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}