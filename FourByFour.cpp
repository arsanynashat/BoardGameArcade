#include "FourByFour.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <utility>

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {


    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}
bool FourByFourBoard::update_board(
    const bgf::Move<char>& move) {

    if (!move.has_origin()) {
        return false;
    }

    auto from_x_opt = move.get_from_x();
    auto from_y_opt = move.get_from_y();

    if (!from_x_opt || !from_y_opt) {
        return false;
    }

    int from_x = *from_x_opt;
    int from_y = *from_y_opt;

    int to_x = move.get_x();
    int to_y = move.get_y();

    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) ||
        !in_bounds(to_x, to_y)) {
        return false;
    }
    if (board[from_x][from_y] != sym ||
        board[to_x][to_y] != BLANK) {
        return false;
    }
    int distance =
        std::abs(to_x - from_x) +
        std::abs(to_y - from_y);

    if (distance != 1) {
        return false;
    }
    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = sym;

    ++n_moves;

    return true;
}
bool FourByFourBoard::undo_move(
    const bgf::Move<char>& move) {

    if (!move.has_origin()) {
        return false;
    }

    auto from_x_opt = move.get_from_x();
    auto from_y_opt = move.get_from_y();

    if (!from_x_opt || !from_y_opt) {
        return false;
    }

    int from_x = *from_x_opt;
    int from_y = *from_y_opt;

    int to_x = move.get_x();
    int to_y = move.get_y();

    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) ||
        !in_bounds(to_x, to_y)) {
        return false;
    }
    if (board[to_x][to_y] != sym ||
        board[from_x][from_y] != BLANK) {
        return false;
    }

    // Restore the previous board state
    board[from_x][from_y] = sym;
    board[to_x][to_y] = BLANK;

    if (n_moves > 0) {
        --n_moves;
    }

    return true;
}
bool FourByFourBoard::is_win(
    const bgf::Player<char>& player) const {

    char sym = player.get_symbol();

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c <= 1; ++c) {

            if (board[r][c] == sym &&
                board[r][c + 1] == sym &&
                board[r][c + 2] == sym) {
                return true;
            }
        }
    }
    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c < 4; ++c) {

            if (board[r][c] == sym &&
                board[r + 1][c] == sym &&
                board[r + 2][c] == sym) {
                return true;
            }
        }
    }
    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {

            if (board[r][c] == sym &&
                board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym) {
                return true;
            }
        }
    }
    for (int r = 0; r <= 1; ++r) {
        for (int c = 2; c <= 3; ++c) {

            if (board[r][c] == sym &&
                board[r + 1][c - 1] == sym &&
                board[r + 2][c - 2] == sym) {
                return true;
            }
        }
    }

    return false;
}
bool FourByFourBoard::is_draw(
    const bgf::Player<char>& player) const {

    return !is_win(player) &&
        get_valid_moves(player.get_symbol()).empty();
}
std::unique_ptr<bgf::Board<char>>
FourByFourBoard::clone() const {

    return std::make_unique<FourByFourBoard>(*this);
}
std::vector<bgf::Move<char>>
FourByFourBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    const int directions[4][2] = {
        { -1,  0 },
        {  1,  0 },
        {  0, -1 },
        {  0,  1 }
    };

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {

            if (board[r][c] != symbol) {
                continue;
            }
            for (int i = 0; i < 4; ++i) {

                int nx = r + directions[i][0];
                int ny = c + directions[i][1];

                if (in_bounds(nx, ny) &&
                    board[nx][ny] == BLANK) {

                    moves.emplace_back(
                        nx, ny, symbol, r, c
                    );
                }
            }
        }
    }

    return moves;
}
FourByFourAIPlayer::FourByFourAIPlayer(
    std::string name, char symbol)
    : bgf::Player<char>(
        std::move(name),
        symbol,
        bgf::PlayerType::AI) {
}

char FourByFourAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}
int FourByFourAIPlayer::evaluate(
    const bgf::Board<char>& sim_board) const {

    const auto& b = sim_board.get_board_matrix();

    char me = this->symbol;
    char opponent = opponent_symbol();

    int score = 0;

    auto evaluate_line = [&](char a, char c, char d) {

        int my_count = 0;
        int opponent_count = 0;

        if (a == me) ++my_count;
        else if (a == opponent) ++opponent_count;

        if (c == me) ++my_count;
        else if (c == opponent) ++opponent_count;

        if (d == me) ++my_count;
        else if (d == opponent) ++opponent_count;

        if (my_count > 0 && opponent_count > 0) {
            return 0;
        }
        if (my_count == 2) return 25;
        if (my_count == 1) return 3;

        if (opponent_count == 2) return -25;
        if (opponent_count == 1) return -3;

        return 0;
    };
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c <= 1; ++c) {

            score += evaluate_line(
                b[r][c],
                b[r][c + 1],
                b[r][c + 2]
            );
        }
    }
    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c < 4; ++c) {

            score += evaluate_line(
                b[r][c],
                b[r + 1][c],
                b[r + 2][c]
            );
        }
    }
    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {

            score += evaluate_line(
                b[r][c],
                b[r + 1][c + 1],
                b[r + 2][c + 2]
            );
        }
    }
    for (int r = 0; r <= 1; ++r) {
        for (int c = 2; c <= 3; ++c) {

            score += evaluate_line(
                b[r][c],
                b[r + 1][c - 1],
                b[r + 2][c - 2]
            );
        }
    }

    return score;
}
int FourByFourAIPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing) const {

    bgf::Player<char> self_probe(
        this->name,
        this->symbol,
        bgf::PlayerType::AI
    );

    bgf::Player<char> opp_probe(
        "Opponent",
        opponent_symbol(),
        bgf::PlayerType::HUMAN
    );

    // Check terminal states
    if (sim_board.is_win(self_probe)) {
        return 100 - depth;
    }

    if (sim_board.is_win(opp_probe)) {
        return depth - 100;
    }

    // Limit the search depth
    if (depth >= MAX_DEPTH) {
        return evaluate(sim_board);
    }

    char current_symbol =
        is_maximizing ? this->symbol : opponent_symbol();

    std::vector<bgf::Move<char>> moves =
        sim_board.get_valid_moves(current_symbol);

    // No available moves means draw
    if (moves.empty()) {
        return 0;
    }

    if (is_maximizing) {

        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves) {

            if (!sim_board.update_board(move)) {
                continue;
            }

            int score = minimax(
                sim_board,
                depth + 1,
                false
            );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else {

        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : moves) {

            if (!sim_board.update_board(move)) {
                continue;
            }

            int score = minimax(
                sim_board,
                depth + 1,
                true
            );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}
std::optional<bgf::Move<char>>
FourByFourAIPlayer::choose_move() {

    const bgf::Board<char>* board =
        this->get_board_ptr();

    if (!board) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> sim_board =
        board->clone();

    if (!sim_board) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty()) {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {

        if (!sim_board->update_board(move)) {
            continue;
        }

        int score = minimax(
            *sim_board,
            1,
            false
        );

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourConsoleUI::setup_players() {

    auto create_player =
        [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {

        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );

        case bgf::PlayerType::AI:
            return std::make_shared<FourByFourAIPlayer>(
                name, symbol
            );

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name,
                symbol,
                bgf::PlayerType::HUMAN
            );
        }
    };

    return {
        create_player("Player O", 'O'),
        create_player("Player X", 'X')
    };
}
std::optional<bgf::Move<char>>
FourByFourConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int from_x, from_y;
    int to_x, to_y;

    std::cout << "\n" << player.get_name()
        << " (" << player.get_symbol() << ")\n";

    std::cout << "Enter FROM row and column, "
        << "then TO row and column (0 to 3).\n";

    std::cout << "Example: 0 1 1 1\n> ";

    while (!(std::cin >>
        from_x >> from_y >> to_x >> to_y) ||

        from_x < 0 || from_x > 3 ||
        from_y < 0 || from_y > 3 ||
        to_x < 0 || to_x > 3 ||
        to_y < 0 || to_y > 3) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Invalid input. "
            << "Enter four numbers between 0 and 3:\n> ";
    }

    return bgf::Move<char>(
        to_x,
        to_y,
        player.get_symbol(),
        from_x,
        from_y
    );
}