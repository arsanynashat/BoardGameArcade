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