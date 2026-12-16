#include "InfinityXO.h"

using namespace std;

InfinityXOBoard::InfinityXOBoard() : bgf::Board<char>(3, 3, ' ')
{
}

bool InfinityXOBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
    {
        return false;
    }

    if (board[x][y] != ' ')
    {
        return false;
    }
    
    board[x][y] = symbol;
    history.push_back({x, y});
    n_moves++;
    
    if (n_moves == 7)
    {
        pair<int, int> oldest = history.front();
        board[oldest.first][oldest.second] = ' ';
        history.pop_front();
        n_moves--;
    }

    return true;
}

bool InfinityXOBoard::is_win(const bgf::Player<char> &player) const
{
    bool row_check = false;
    bool column_check = false;
    bool diagonal_check = false;
    char symbol = player.get_symbol();

    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
        {
            row_check = true;
        }
    }
    
    for (int i = 0; i < 3; i++)
    {
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
        {
            column_check = true;
        }
    }

    diagonal_check = (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) || 
    (board[2][0] == symbol && board[1][1] == symbol && board[0][2] == symbol);

    return row_check || column_check || diagonal_check;
}

bool InfinityXOBoard::is_draw(const bgf::Player<char> &player) const
{
    return false;
}

vector<bgf::Move<char>> InfinityXOBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == ' ')
            {
                valid_moves.push_back({i, j, symbol});
            }
        }
    }
    
    return valid_moves;
}

// ############# InfinityXOConsoleUI #############

InfinityXOConsoleUI::InfinityXOConsoleUI() : bgf::ConsoleUI<char>(3)
{

}

shared_ptr<bgf::Player<char>> InfinityXOConsoleUI::create_player(const string& label, char symbol)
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
        return make_shared<bgf::RandomPlayer<char>>(player_name, symbol);
    }

    return make_shared<bgf::Player<char>>(player_name, symbol, bgf::PlayerType::HUMAN);
}

array<shared_ptr<bgf::Player<char>>, 2> InfinityXOConsoleUI::setup_players()
{
    return { create_player("Player X", 'X'), create_player("Player O", 'O')};
}

optional<bgf::Move<char>> InfinityXOConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), please enter x and y (FROM 0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        cin.clear();
        cin.ignore(10000, '\n');

        cout << "Invalid input. Please enter x and y (MUST be from 0 to 2): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
