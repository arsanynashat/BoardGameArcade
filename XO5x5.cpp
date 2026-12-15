#include "XO5x5.h"

using namespace std;

XO5x5Board::XO5x5Board() : bgf::Board<char>(5, 5, ' ')
{
}

bool XO5x5Board::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    int count = 0;

    if (!in_bounds(x, y) || board[x][y] != ' ')
    {
        return false;
    }

    board[x][y] = symbol;
    n_moves++;

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (i <= 2)
            {
                if (board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol)
                {
                    count++;
                }
                
            }
            if (j <= 2)
            {
                if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol)
                {
                    count++;
                }
            }
            if (i <= 2 && j <= 2)
            {
                if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol)
                {
                    count++;
                }
            }
            if (i <= 2 && j >= 2)
            {
                if (board[i][j] == symbol && board[i + 1][j - 1] == symbol && board[i + 2][j - 2] == symbol)
                {
                    count++;
                }
            }
        }
    }

    if (symbol == 'X')
    {
        count_x = count;
    }
    else
    {
        count_o = count;
    }
    
    return true;
}

bool XO5x5Board::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
    {
        return false;
    }

    char symbol = player.get_symbol();

    if (symbol == 'X')
    {
        return (count_x > count_o);
    }
    
    return (count_o > count_x);
}

bool XO5x5Board::is_lose(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
    {
        return false;
    }

    char symbol = player.get_symbol();

    if (symbol == 'X')
    {
        return (count_x < count_o);
    }
    
    return (count_o < count_x);
}

bool XO5x5Board::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
    {
        return false;
    }
    
    return (count_o == count_x);
}

vector<bgf::Move<char>> XO5x5Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == ' ')
            {
                valid_moves.push_back({i, j, symbol});
            }
        }
    }
    
    return valid_moves;
}

XO5x5ConsoleUI::XO5x5ConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

shared_ptr<bgf::Player<char>> XO5x5ConsoleUI::create_player(const string& label, char symbol)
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

array<shared_ptr<bgf::Player<char>>, 2> XO5x5ConsoleUI::setup_players()
{
    return { create_player("Player X", 'X'), create_player("Player O", 'O')};
}

optional<bgf::Move<char>> XO5x5ConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), please enter x and y (FROM 0 to 4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Please enter x and y (MUST be from 0 to 4): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}