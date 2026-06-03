#include "MSTextController.h"

#include <iostream>

MSTextController::MSTextController(MinesweeperBoard& b, MSBoardTextView& v)
    : board(b), view(v)
{
}

void MSTextController::play()
{
    std::cout << "Commands:\n"
        << "  r row col  - reveal field\n"
        << "  f row col  - toggle flag\n"
        << "  d          - debug display\n"
        << "  q          - quit\n\n";

    while (board.getGameState() == RUNNING)
    {
        view.display();
        std::cout << "> ";

        char command;
        std::cin >> command;

        if (!std::cin)
            return;

        if (command == 'q')
            return;

        if (command == 'd')
        {
            board.debug_display();
            continue;
        }

        int row, col;
        std::cin >> row >> col;

        if (command == 'r')
            board.revealField(row, col);
        else if (command == 'f')
            board.toggleFlag(row, col);
        else
            std::cout << "Unknown command.\n";
    }

    view.display();
    if (board.getGameState() == FINISHED_WIN)
        std::cout << "You won!\n";
    else if (board.getGameState() == FINISHED_LOSS)
        std::cout << "You lost!\n";
}
