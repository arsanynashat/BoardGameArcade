#include "Four_in_row.h"
#include<limits>
#include<iostream>

FourInRowBoard::FourInRowBoard():bgf::Board<char>(6,7,BLANK){

}


bool FourInRowBoard::update_board(const bgf::Move<char>& move){
    int col = move.get_y();
    if (col < 0 || col > 6) return false;

    bool found = false;
    int  free = 0;
    // Scan from lowest row to find free cell
    for (int i = rows-1;i>=0;i--){
        if (board[i][col]==BLANK){
            free = i;
            found = true;
            break;
        } 
    }
    if (!found) return false;

    board[free][col]= move.get_symbol();
    n_moves++;
    return true;
}

bool FourInRowBoard::is_win(const bgf::Player<char>& player)const{
    char sym = player.get_symbol();
    std::array<int,4> rowSteps={0,1,1,1};
    std::array<int,4> colSteps={1,0,1,-1};
    for (int i=0;i<rows;i++){
        for (int j=0;j<columns;j++){
            // Checking my symbol only
            if (board[i][j]!=sym){
                continue;
            }
            // loop over four dircetions,why? because we already scanned it in another cell we just pick unique directions 
            for (int d = 0;d<4;d++){
                // i + 3 * 1, j + 3 * 0   looking in one direction
                if (!in_bounds(i + 3*rowSteps[d],j + 3*colSteps[d])){
                    continue;
                }
                // walking one by one starting from our cell 
                bool all = true;
                for (int k=0;k<4;k++){
                    if (board[i + k * rowSteps[d]][j + k * colSteps[d]]!=sym){
                        all = false;
                        break;
                    }
                }
                if (all) return true;
            }
        }
    }
        return false;
}



bool FourInRowBoard::is_draw(const bgf::Player<char>& player)const{
    return (n_moves==42 && !is_win(player));
}
std::vector<bgf::Move<char>> FourInRowBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;

    for (int j =0;j<columns;j++){
        // we exclude columns that is full and it has something in the top
        if (board[0][j]!=BLANK){
            continue;
        }
        for (int i = rows-1;i>=0;i--){
            if (board[i][j]==BLANK){
                moves.emplace_back(i,j,symbol);
                break;
            }
        }
    }
    return moves;
}

FourInRowConsoleUI::FourInRowConsoleUI():bgf::ConsoleUI<char>(3){

}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInRowConsoleUI::setup_players() {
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
        // case bgf::PlayerType::AI:
        //     return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1 (X)", 'X'),
        create_player("Player 2 (O)", 'O')
    };
}

std::optional<bgf::Move<char>> FourInRowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x (0 to 6) ";

    while (!(std::cin >> col ) || col < 0 || col > 6 ) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter number between 0 and 6: ";
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}