#include "BoardGame_Framework.h"
#include "InfinityXO.h"
#include "Numerical_Game.h"
#include "Memory_Game.h"
#include "SUS_Game.h"
#include "Four_in_row.h"
#include "Pyramids.h"
#include "FourByFour.h"
#include "MisereXO.h"
#include "DiamondXO.h"
#include "XO5x5.h"
#include "WordXO.h"
#include "Game.h"

#include <iostream>

using namespace std;

void menu(const vector <unique_ptr<Game>>& games)
{
    while (true) 
    {
        cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n";

        for (size_t i = 0; i < games.size(); i++)
        {
            cout <<"[" << i + 1 << "] " << games[i]->get_name() << "\n";
        }

        cout << "[0] Exit\nChoose: ";

        int choice;

        if (!(cin >> choice) || choice < 0 || choice > static_cast<int>(games.size()))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Please enter a number from (0 to " << games.size() << ").\n";

            continue;
        }

        if (choice == 0) break;

        games[choice - 1]->play();
    }
}

int main() 
{
    vector <unique_ptr<Game>> games;

    games.push_back(make_unique<ConsoleGame<int, NumericalBoard, NumericalConsoleUI>>("Numerical XO"));
    games.push_back(make_unique<ConsoleGame<char, InfinityXOBoard, InfinityXOConsoleUI>>("Infinity XO"));
    games.push_back(make_unique<ConsoleGame<char, MemoryXOBoard, MemoryXOConsoleUI>>("Memory XO")); 

    games.push_back(make_unique<ConsoleGame<char, SUSBoard, SUSConsoleUI>>("SUS XO"));
    games.push_back(make_unique<ConsoleGame<char, FourInRowBoard, FourInRowConsoleUI>>("FourInRow XO"));
    
    games.push_back(make_unique<ConsoleGame<char, FourByFourBoard, FourByFourConsoleUI>>("4x4 XO"));
    games.push_back(make_unique<ConsoleGame<char, PyramidBoard, PyramidConsoleUI>>("Pyramid XO"));

    games.push_back(make_unique<ConsoleGame<char, MisereXOBoard, MisereXOConsoleUI>>("Misere XO"));
    games.push_back(make_unique<ConsoleGame<char, DiamondXOBoard, DiamondXOConsoleUI>>("Diamond XO"));

    games.push_back(make_unique<ConsoleGame<char, XO5x5Board, XO5x5ConsoleUI>>("5 x 5 XO"));
    games.push_back(make_unique<ConsoleGame<char, WordXOBoard, WordXOConsoleUI>>("Word XO"));

    menu(games);

    return 0;
}