#include "MisereXO.h"
#include <algorithm>

using namespace std;

MisereXOBoard::MisereXOBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MisereXOBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ') 
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool MisereXOBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ') 
        return false;

    board[x][y] = ' ';
    n_moves--;

    return true;
}

bool MisereXOBoard::is_win(const bgf::Player<char>& player) const
{
    return false;
}

bool MisereXOBoard::is_lose(const bgf::Player<char>& player) const
{
    bool row_check = false;
    bool column_check = false;
    bool diagonal_check = false;
    char symbol = player.get_symbol();

    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
            row_check = true;
    }
    
    for (int i = 0; i < 3; i++)
    {
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
            column_check = true;
    }

    diagonal_check = (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) || 
    (board[2][0] == symbol && board[1][1] == symbol && board[0][2] == symbol);

    return row_check || column_check || diagonal_check;
}

bool MisereXOBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && !is_lose(player);
}

unique_ptr<bgf::Board<char>> MisereXOBoard::clone() const
{
    return make_unique<MisereXOBoard>(*this);
}

vector<bgf::Move<char>> MisereXOBoard::get_valid_moves(char symbol) const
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

// ############# MisereXOMinimaxPlayer #############

MisereXOMinimaxPlayer::MisereXOMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char MisereXOMinimaxPlayer::opponent_symbol() const
{
    return (this->symbol) == 'X' ? 'O' : 'X';
}

int MisereXOMinimaxPlayer::minimax(bgf::Board<char>& simulated_board, int depth, bool is_ai_turn) const
{
    bgf::Player<char> ai_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (simulated_board.is_lose(ai_probe)) return depth - 10; // AI completed a line: it loses (a later loss is less bad)

    if (simulated_board.is_lose(opponent_probe)) return 10 - depth; // Opponent completed a line: AI wins (a sooner win is better)

    if (simulated_board.is_draw(ai_probe)) return 0;

    if (is_ai_turn)
    {
        int highest_score = numeric_limits<int>::min();

        for (const auto& possible_move : simulated_board.get_valid_moves(this->symbol))
        {
            simulated_board.update_board(possible_move);
            highest_score = max(highest_score, minimax(simulated_board, depth + 1, false));

            simulated_board.undo_move(possible_move);
        }
        
        return highest_score;
    }
    else
    {
        int lowest_score = numeric_limits<int>::max();

        for (const auto& possible_move : simulated_board.get_valid_moves(opponent_symbol()))
        {
            simulated_board.update_board(possible_move);
            lowest_score = min(lowest_score, minimax(simulated_board, depth + 1, true));

            simulated_board.undo_move(possible_move);
        }

        return lowest_score;
    }
}

optional<bgf::Move<char>> MisereXOMinimaxPlayer::choose_move()
{
    const bgf::Board<char>* real_board = this->get_board_ptr();

    if (!real_board) return nullopt;

    unique_ptr<bgf::Board<char>> simulated_board = real_board->clone();

    if (!simulated_board) return nullopt;

    vector<bgf::Move<char>> possible_moves = simulated_board->get_valid_moves(this->symbol);

    if (possible_moves.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& possible_move : possible_moves)
    {
        simulated_board->update_board(possible_move);

        int move_score = minimax(*simulated_board, 0, false);

        simulated_board->undo_move(possible_move);

        if (move_score > best_score)
        {
            best_score = move_score;
            best_move = possible_move;
        }
    }

    return best_move;
}

// ############# MisereXOConsoleUI #############

MisereXOConsoleUI::MisereXOConsoleUI() : bgf::ConsoleUI<char>(3) {}

shared_ptr<bgf::Player<char>> MisereXOConsoleUI::create_player(const string& label, char symbol)
{
    string player_name = prompt_player_name(label);
    
    bgf::PlayerType player_type = prompt_player_type(label);

    switch(player_type)
    {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(player_name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<MisereXOMinimaxPlayer>(player_name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(player_name, symbol, bgf::PlayerType::HUMAN);
    }
}

array<shared_ptr<bgf::Player<char>>, 2> MisereXOConsoleUI::setup_players()
{
    return { create_player("Player X", 'X'), create_player("Player O", 'O')};
}

optional<bgf::Move<char>> MisereXOConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), please enter x and y (FROM 0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<std::streamsize>::max(), '\n');

        cout << "Invalid input. Please enter x and y (MUST be from 0 to 2): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}