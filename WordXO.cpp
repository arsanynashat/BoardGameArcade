#include "WordXO.h"
#include <fstream>

using namespace std;

WordXOBoard::WordXOBoard() : bgf::Board<char>(3, 3, ' ')
{
    ifstream file("dic.txt");
    if (!file)
    {
        cout << "Could not open dic.txt\n";
        return;
    }

    string word;
    while (file >> word)
    {
        dictionary.insert(word);
    }
}

bool WordXOBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ' || symbol < 'A' || symbol > 'Z')
    {
        return false;
    }
    
    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool WordXOBoard::is_win(const bgf::Player<char> &player) const
{
    bool isFound = false;
    for (int i = 0; i < 3; i++)
    {
        if (dictionary.count({board[i][0], board[i][1], board[i][2]}))
        {
            isFound = true;
        }     
    }

    for (int j = 0; j < 3; j++)
    {
        if (dictionary.count({board[0][j], board[1][j], board[2][j]}))
        {
            isFound = true;
        }     
    }

    if (dictionary.count({board[0][0], board[1][1], board[2][2]}) 
    || dictionary.count({board[2][0], board[1][1], board[0][2]}))
    {
        isFound = true;
    }
    
    return isFound;
}

bool WordXOBoard::is_draw(const bgf::Player<char> &player) const
{
    return (n_moves == 9 && !is_win(player));
}

vector<bgf::Move<char>> WordXOBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == ' ')
            {
                for (int k = 0; k < 26; k++)
                {
                    char letter = 'A' + k;
                    valid_moves.push_back({i, j, letter});
                }
            }
        }
    }
    
    return valid_moves;
}

WordXOConsoleUI::WordXOConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

shared_ptr<bgf::Player<char>> WordXOConsoleUI::create_player(const string& label, char symbol)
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

array<shared_ptr<bgf::Player<char>>, 2> WordXOConsoleUI::setup_players()
{
    return { create_player("Player 1", '1'), create_player("Player 2", '2')};
}

optional<bgf::Move<char>> WordXOConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    char letter;

    cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")\n";
    cout << "please enter x and y (FROM 0 to 2) and a letter (FROM A to Z): ";
    while (!(cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || letter < 'A' || letter > 'Z')
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Please enter x and y (MUST be from 0 to 2) and a letter (MUST be from A to Z): ";
    }

    return bgf::Move<char>(x, y, letter);
}