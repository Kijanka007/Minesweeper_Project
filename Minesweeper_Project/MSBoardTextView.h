#pragma once

#include "MinesweeperBoard.h"

class MSBoardTextView
{
private:
    MinesweeperBoard& board;

public:
    explicit MSBoardTextView(MinesweeperBoard& board);
    void display() const;
};
