#include "MinesweeperBoard.h"
#include "MSBoardTextView.h"
#include "MSTextController.h"
#include "MSSFMLView.h"
#include "MSSFMLController.h"

#include <iostream>

GameMode chooseMode()
{
    std::cout << "Choose game mode:\n"
        << "0 - DEBUG\n"
        << "1 - EASY\n"
        << "2 - NORMAL\n"
        << "3 - HARD\n"
        << "> ";

    int modeChoice = 1;
    std::cin >> modeChoice;

    switch (modeChoice)
    {
    case 0: return DEBUG;
    case 2: return NORMAL;
    case 3: return HARD;
    case 1:
    default: return EASY;
    }
}

bool playOneGame()
{
    int width = 10;
    int height = 10;

    std::cout << "Board width: ";
    std::cin >> width;
    std::cout << "Board height: ";
    std::cin >> height;

    GameMode mode = chooseMode();

    MinesweeperBoard board(width, height, mode);

    std::cout << "Choose interface:\n"
        << "1 - Console\n"
        << "2 - SFML window\n"
        << "> ";

    int interfaceChoice = 1;
    std::cin >> interfaceChoice;

    if (interfaceChoice == 2)
    {
        MSSFMLView view(board);
        MSSFMLController controller(view, board);
        return controller.play(mode == DEBUG);
    }

    MSBoardTextView view(board);
    MSTextController controller(board, view);
    controller.play();

    return false;
}

int main()
{
    bool restart = true;

    while (restart)
    {
        restart = playOneGame();
    }

    return 0;
}
