#include "Numerical_Game.h"
using namespace std;
NumericalBoard::NumericalBoard():bgf::Board<int>(3,3,0){

}

bool NumericalBoard::update_board(const bgf::Move<int>& move){
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();
    
    if (!in_bounds(x, y) || board[x][y] != 0 || sym >9 || sym < 1 ||used[sym]) {
        return false;
    }
    used[sym] = true;
    board[x][y]=sym;
    last_mover_parity = (sym % 2== 0) ? 2:1; // Last player has played 1 if odd 2 if even
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player)const{
    int s = player.get_symbol();
    if (s!=last_mover_parity) return false; // Last player who played only who can win, so you check the last player who played
    for (int i =0;i<3;i++){
        if (board[i][0]+board[i][1]+board[i][2]==15 && (board[i][0]!=0&&board[i][1]!=0&& board[i][2]!=0)) // check row sum == 15?
        {
            return true;
        }
        if (board[0][i]+board[1][i]+board[2][i]==15 && (board[0][i]!=0&& board[1][i]!=0 &&board[2][i]!=0)) // check col sum ? == 15
        {
            return true;
        }
    }
    if (board[0][0]+board[1][1]+board[2][2]==15 && (board[0][0]!=0 && board[1][1]!=0 && board[2][2]!=0)){ // check diagonals sum ? ==15
        return true;
    }
    if (board[0][2]+board[1][1]+board[2][0]==15 && (board[0][2]!=0 && board[1][1]!=0 && board[2][0]!=0)){ //check diagonals sum ? ==15
        return true;
    }
    return false;
    
}
// Check for draw
bool NumericalBoard::is_draw(const bgf::Player<int>&player)const{
    return n_moves==9 && !is_win(player);
}

// The available numbers for each player after we look up at the array of bool for the numbers starting from 1 to 9
std::vector<int>NumericalBoard::available_numbers(int marker)const{
    std::vector<int> remaining;
    if (marker==1){
        for (int i =1;i<=9;i+=2){
            if (!used[i]){
                remaining.push_back(i);
            }
        }
    }
    if (marker==2){
        for (int i =2;i<=8;i+=2){
            if (!used[i]){
                remaining.push_back(i);
            }
        }
    }
    return remaining;
}

// THis makes a pair of valid moves like (3,3,4) go to cell [3][3] and put 3,
// the engine uses it for random_player 
std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const{
    std::vector<bgf::Move<int>> moves;
    
    std::vector<int>remaining = available_numbers(symbol);

    for (int i=0;i<3;i++){
        for (int j=0;j<3;j++){
            if (board[i][j]==0){
                for (int n : remaining){
                    moves.emplace_back(i,j,n);
                }
            }
        }
    }
    return moves;
}

// Constructor
NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3)
{
}

shared_ptr<bgf::Player<int>> NumericalConsoleUI::create_player(const string& label, int symbol)
{
    string player_name;
    cout << "Enter " << label << " name: ";
    getline(cin >> ws, player_name);

    cout << "Choose " << label << " type:\n"
         << "1. Human\n"
         << "2. Random Computer\n> ";

    int choice;
    while (!(cin >> choice) || choice < 1 || choice > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    if (choice == 2)
    {
        return make_shared<bgf::RandomPlayer<int>>(player_name, symbol);
    }

    return make_shared<bgf::Player<int>>(player_name, symbol, bgf::PlayerType::HUMAN);
}

array<shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players()
{
    array<shared_ptr<bgf::Player<int>>, 2> players;

    cout << "\n--- Player 1 (Odd Numbers) ---\n";
    players[0] = create_player("Player 1", 1);

    cout << "\n--- Player 2 (Even Numbers) ---\n";
    players[1] = create_player("Player 2", 2);

    return players;
}

optional<bgf::Move<int>>
NumericalConsoleUI::get_human_move(const bgf::Player<int>& player)
{
    int x, y, num;
    vector<int> numbers;
    const NumericalBoard* numericalBoard =
        dynamic_cast<const NumericalBoard*>(player.get_board_ptr());

    if (numericalBoard != nullptr)
    {
        cout << "\nAvailable numbers: ";

        numbers =
            numericalBoard->available_numbers(player.get_symbol());

        for (int n : numbers)
            cout << n << " ";

        cout << "\n";
    }

    while (true)
    {
        cout << "\nEnter row (0-2), column (0-2), and number: ";

        if (!(cin >> x >> y >> num))
        {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (x < 0 || x > 2 || y < 0 || y > 2)
        {
            cout << "Invalid position!\n";
            continue;
        }

        if (num < 1 || num > 9)
        {
            cout << "Number must be from 1 to 9!\n";
            continue;
        }

        if (player.get_symbol() == 1 && num % 2 == 0)
        {
            cout << "You must choose an odd number!\n";
            continue;
        }

        if (player.get_symbol() == 2 && num % 2 != 0)
        {
            cout << "You must choose an even number!\n";
            continue;
        }

        bool found=false;
        for (int n:numbers){
            if(n==num){
                found=true;
            }
        }
        if (!found){
            cout << "Not available, Available numbers: ";
            for (int n:numbers) {
                cout << n << " ";
            }
            cout << "\n";
            continue;   
        }

        break;
    }

    return bgf::Move<int>(x, y, num);
}
