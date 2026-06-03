#include "MSBoardTextView.h"

#include <iostream>

MSBoardTextView::MSBoardTextView(MinesweeperBoard& b)
    : board(b)
{
}

void MSBoardTextView::display() const
{
    std::cout << "   ";
    for (int c = 0; c < board.getBoardWidth(); ++c)
        std::cout << c << ' ';
    std::cout << '\n';

    for (int r = 0; r < board.getBoardHeight(); ++r)
    {
        std::cout << r << ' ';
        if (r < 10) std::cout << ' ';

        for (int c = 0; c < board.getBoardWidth(); ++c)
            std::cout << board.getFieldInfo(r, c) << ' ';

        std::cout << '\n';
    }
}
