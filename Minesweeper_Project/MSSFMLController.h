#pragma once

#include "MinesweeperBoard.h"
#include "MSSFMLView.h"

class MSSFMLController
{
private:
    MSSFMLView& view;
    MinesweeperBoard& board;

    bool mouseToBoard(int mouseX, int mouseY, int& row, int& col) const;
    bool mouseOnSmiley(int mouseX, int mouseY) const;

public:
    MSSFMLController(MSSFMLView& view, MinesweeperBoard& board);
    bool play(bool debug = false);
};
