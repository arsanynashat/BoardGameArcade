#pragma once

#include "BoardGame_Framework.h"

class Game
{
protected:
    std::string name;

public:
    Game(std::string name) : name(name) {}
    virtual ~Game() = default;

    std::string get_name() const { return name; }
    virtual void play() = 0;
};

template <typename T, typename BoardType, typename UIType>
class ConsoleGame : public Game
{
public:
    ConsoleGame(std::string name) : Game(name) {}

    void play() override
    {
        auto ui = std::make_shared<UIType>();
        auto board = std::make_shared<BoardType>();
        auto players = ui->setup_players();

        bgf::GameEngine<T> game(board, players, ui);
        game.run();
    }
};