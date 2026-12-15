#include "DiamondXO.h"
#include <algorithm>
#include <cstdlib>

using namespace std;

// The 4 line directions: horizontal, vertical, diagonal, anti-diagonal
// (Row Step, Col Step). (0, 1) steps right, (1, 0) steps down, (1, 1) steps down-right, (1, -1) steps down-left.
const int ROW_STEP[4] = {0, 1, 1, 1};
const int COLUMN_STEP[4] = {1, 0, 1, -1};

DiamondXOBoard::DiamondXOBoard() : bgf::Board<char>(7, 7, ' ') {}

bool DiamondXOBoard::is_playable(int row, int col)
{
    return abs(row - 3) + abs(col - 3) <= 3;
}

bool DiamondXOBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ' || !is_playable(x, y)) 
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool DiamondXOBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ' || !is_playable(x, y))
        return false;

    board[x][y] = ' ';
    n_moves--;

    return true;
}

bool DiamondXOBoard::has_line(char symbol, int length, int direction) const
{
    for (int row = 0; row < 7; row++)
    {
        for (int col = 0; col < 7; col++)
        {
            int count = 0;

            while (count < length)
            {
                int checking_row = row + count * ROW_STEP[direction];
                int checking_col = col + count * COLUMN_STEP[direction];

                if (!in_bounds(checking_row, checking_col) || board[checking_row][checking_col] != symbol)
                    break;
                
                count++;
            }

            if (count == length) return true;
        }
    }

    return false;
}

bool DiamondXOBoard::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    for (int three_line_direction = 0; three_line_direction < 4; three_line_direction++)
    {
        if (!has_line(symbol, 3, three_line_direction))
            continue;

        for (int four_line_direction = 0; four_line_direction < 4; four_line_direction++)
        {

            if (four_line_direction != three_line_direction && has_line(symbol, 4, four_line_direction))
                return true;

        }
    }

    return false;
}

bool DiamondXOBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 25 && !is_win(player);
}

unique_ptr<bgf::Board<char>> DiamondXOBoard::clone() const
{
    return make_unique<DiamondXOBoard>(*this);
}

vector<bgf::Move<char>> DiamondXOBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            if (is_playable(i, j) && board[i][j] == ' ')
            {
                valid_moves.push_back({i, j, symbol});
            }
        }
    }
    
    return valid_moves;
}

// ############# DiamondXOMinimaxPlayer #############

static const int MAX_DEPTH = 4;

DiamondXOMinimaxPlayer::DiamondXOMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char DiamondXOMinimaxPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

// depth = how many moves have been simulated so far
int DiamondXOMinimaxPlayer::minimax(bgf::Board<char>& simulated_board, int depth, bool is_ai_turn) const
{
    bgf::Player<char> ai_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (simulated_board.is_win(ai_probe)) return 10 - depth;        // AI wins (a sooner win is better)

    if (simulated_board.is_win(opponent_probe)) return depth - 10;  // Opponent wins (a later loss is less bad)

    if (simulated_board.is_draw(ai_probe)) return 0;

    if (depth == MAX_DEPTH) return 0;                               // looked far enough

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

optional<bgf::Move<char>> DiamondXOMinimaxPlayer::choose_move()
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

        int move_score = minimax(*simulated_board, 1, false);

        simulated_board->undo_move(possible_move);

        if (move_score > best_score)
        {
            best_score = move_score;
            best_move = possible_move;
        }
    }

    return best_move;
}

// ############# DiamondXOConsoleUI #############

DiamondXOConsoleUI::DiamondXOConsoleUI() : bgf::ConsoleUI<char>(3) {}

void DiamondXOConsoleUI::display_board_matrix(const vector<vector<char>>& matrix) const
{
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    cout << "\n    ";
    for (int col = 0; col < cols; col++)
        cout << "  " << col << " ";

    cout << "\n";

    for (int row = 0; row < rows; row++)
    {
        int first_col = abs(row - 3);
        int cell_count = 7 - 2 * first_col;

        if (row <= 3)
        {
            cout << "    " << string(first_col * 4, ' ') << string(cell_count * 4 + 1, '-') << "\n";
        }

        cout << " " << row << "  " << string(first_col * 4, ' ') << "|";

        for (int col = first_col; col < first_col + cell_count; col++)
            cout << " " << matrix[row][col] << " |";

        cout << "\n";

        if (row >= 3)
        {
            cout << "    " << string(first_col * 4, ' ') << string(cell_count * 4 + 1, '-') << "\n";
        }
    }

    cout << endl;
}

shared_ptr<bgf::Player<char>> DiamondXOConsoleUI::create_player(const string& label, char symbol)
{
    string player_name = prompt_player_name(label);
    
    bgf::PlayerType player_type = prompt_player_type(label);

    switch(player_type)
    {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(player_name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<DiamondXOMinimaxPlayer>(player_name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(player_name, symbol, bgf::PlayerType::HUMAN);
    }
}

array<shared_ptr<bgf::Player<char>>, 2> DiamondXOConsoleUI::setup_players()
{
    return { create_player("Player X", 'X'), create_player("Player O", 'O')};
}

optional<bgf::Move<char>> DiamondXOConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), please enter x and y (FROM 0 to 6): ";

    while (!(cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 || !DiamondXOBoard::is_playable(x, y))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Please enter a cell inside the diamond (x and y from 0 to 6): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}