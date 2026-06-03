#include "MinesweeperBoard.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <random>
#include <vector>

MinesweeperBoard::MinesweeperBoard()
    : width(5), height(7), mineCount(0), mode(DEBUG), state(RUNNING), firstAction(true)
{
    clearBoard();
    initializeFields();

    board[0][0].hasMine = true;
    board[1][1].isRevealed = true;
    board[0][2].hasMine = true;
    board[0][2].hasFlag = true;
    mineCount = 2;
}

MinesweeperBoard::MinesweeperBoard(int w, int h, GameMode gameMode)
    : width(w), height(h), mineCount(0), mode(gameMode), state(RUNNING), firstAction(true)
{
    if (width < 1) width = 1;
    if (height < 1) height = 1;
    if (width > MAX_SIZE) width = MAX_SIZE;
    if (height > MAX_SIZE) height = MAX_SIZE;

    clearBoard();
    initializeFields();

    const int area = width * height;

    switch (mode)
    {
    case DEBUG:
        placeDebugMines();
        break;
    case EASY:
        placeRandomMines(static_cast<int>(std::ceil(area * 0.10)));
        break;
    case NORMAL:
        placeRandomMines(static_cast<int>(std::ceil(area * 0.20)));
        break;
    case HARD:
        placeRandomMines(static_cast<int>(std::ceil(area * 0.30)));
        break;
    }
}

bool MinesweeperBoard::isInside(int row, int col) const
{
    return row >= 0 && row < height && col >= 0 && col < width;
}

void MinesweeperBoard::clearBoard()
{
    for (int r = 0; r < MAX_SIZE; ++r)
    {
        for (int c = 0; c < MAX_SIZE; ++c)
        {
            board[r][c] = Field{};
        }
    }
}

void MinesweeperBoard::initializeFields()
{
    for (int r = 0; r < height; ++r)
    {
        for (int c = 0; c < width; ++c)
        {
            board[r][c].hasMine = false;
            board[r][c].hasFlag = false;
            board[r][c].isRevealed = false;
        }
    }
}

void MinesweeperBoard::placeDebugMines()
{
    mineCount = 0;

    for (int r = 0; r < height; ++r)
    {
        for (int c = 0; c < width; ++c)
        {
            const bool diagonal = (r == c);
            const bool firstRow = (r == 0);
            const bool everySecondInFirstColumn = (c == 0 && r % 2 == 0);

            if (diagonal || firstRow || everySecondInFirstColumn)
            {
                if (!board[r][c].hasMine)
                {
                    board[r][c].hasMine = true;
                    ++mineCount;
                }
            }
        }
    }
}

void MinesweeperBoard::placeRandomMines(int minesToPlace)
{
    const int area = width * height;
    if (minesToPlace > area - 1) minesToPlace = area - 1;
    if (minesToPlace < 0) minesToPlace = 0;

    std::vector<int> positions;
    positions.reserve(area);
    for (int i = 0; i < area; ++i)
        positions.push_back(i);

    static std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
    std::shuffle(positions.begin(), positions.end(), rng);

    mineCount = 0;
    for (int i = 0; i < minesToPlace; ++i)
    {
        const int pos = positions[i];
        const int row = pos / width;
        const int col = pos % width;
        board[row][col].hasMine = true;
        ++mineCount;
    }
}

void MinesweeperBoard::moveMineFrom(int row, int col)
{
    if (!isInside(row, col) || !board[row][col].hasMine || mode == DEBUG)
        return;

    for (int r = 0; r < height; ++r)
    {
        for (int c = 0; c < width; ++c)
        {
            if (!board[r][c].hasMine && !(r == row && c == col))
            {
                board[r][c].hasMine = true;
                board[row][col].hasMine = false;
                return;
            }
        }
    }
}

void MinesweeperBoard::updateWinState()
{
    if (state != RUNNING)
        return;

    for (int r = 0; r < height; ++r)
    {
        for (int c = 0; c < width; ++c)
        {
            if (!board[r][c].hasMine && !board[r][c].isRevealed)
                return;
        }
    }

    state = FINISHED_WIN;
}

int MinesweeperBoard::getBoardWidth() const
{
    return width;
}

int MinesweeperBoard::getBoardHeight() const
{
    return height;
}

int MinesweeperBoard::getMineCount() const
{
    return mineCount;
}

int MinesweeperBoard::getFlagCount() const
{
    int flags = 0;
    for (int r = 0; r < height; ++r)
    {
        for (int c = 0; c < width; ++c)
        {
            if (board[r][c].hasFlag)
                ++flags;
        }
    }
    return flags;
}

bool MinesweeperBoard::hasMineAt(int row, int col) const
{
    return isInside(row, col) && board[row][col].hasMine;
}

int MinesweeperBoard::countMines(int row, int col) const
{
    if (!isInside(row, col) || !board[row][col].isRevealed)
        return -1;

    int count = 0;
    for (int dr = -1; dr <= 1; ++dr)
    {
        for (int dc = -1; dc <= 1; ++dc)
        {
            if (dr == 0 && dc == 0)
                continue;

            const int nr = row + dr;
            const int nc = col + dc;
            if (isInside(nr, nc) && board[nr][nc].hasMine)
                ++count;
        }
    }

    return count;
}

bool MinesweeperBoard::hasFlag(int row, int col) const
{
    if (!isInside(row, col))
        return false;
    if (board[row][col].isRevealed)
        return false;
    return board[row][col].hasFlag;
}

void MinesweeperBoard::toggleFlag(int row, int col)
{
    if (!isInside(row, col) || board[row][col].isRevealed || state != RUNNING)
        return;

    board[row][col].hasFlag = !board[row][col].hasFlag;
    firstAction = false;
}

void MinesweeperBoard::revealEmptyArea(int row, int col)
{
    if (!isInside(row, col))
        return;

    if (board[row][col].isRevealed || board[row][col].hasFlag)
        return;

    board[row][col].isRevealed = true;

    if (countMines(row, col) != 0)
        return;

    for (int r = row - 1; r <= row + 1; ++r)
    {
        for (int c = col - 1; c <= col + 1; ++c)
        {
            if (r == row && c == col)
                continue;

            revealEmptyArea(r, c);
        }
    }
}

void MinesweeperBoard::revealField(int row, int col)
{
    if (!isInside(row, col) || board[row][col].isRevealed || state != RUNNING || board[row][col].hasFlag)
        return;

    if (firstAction && board[row][col].hasMine && mode != DEBUG)
        moveMineFrom(row, col);

    firstAction = false;

    if (board[row][col].hasMine)
    {
        board[row][col].isRevealed = true;
        state = FINISHED_LOSS;
        return;
    }

    revealEmptyArea(row, col);
    updateWinState();
}

bool MinesweeperBoard::isRevealed(int row, int col) const
{
    if (!isInside(row, col))
        return false;
    return board[row][col].isRevealed;
}

GameState MinesweeperBoard::getGameState() const
{
    return state;
}

char MinesweeperBoard::getFieldInfo(int row, int col) const
{
    if (!isInside(row, col))
        return '#';

    const Field& f = board[row][col];

    if (!f.isRevealed && f.hasFlag)
        return 'F';
    if (!f.isRevealed)
        return '_';
    if (f.hasMine)
        return 'x';

    const int minesAround = countMines(row, col);
    if (minesAround == 0)
        return ' ';

    return static_cast<char>('0' + minesAround);
}

void MinesweeperBoard::debug_display() const
{
    std::cout << "   ";
    for (int c = 0; c < width; ++c)
        std::cout << c << "   ";
    std::cout << '\n';

    for (int r = 0; r < height; ++r)
    {
        std::cout << r << " ";
        if (r < 10) std::cout << " ";

        for (int c = 0; c < width; ++c)
        {
            std::cout << '['
                << (board[r][c].hasMine ? 'M' : '.')
                << (board[r][c].isRevealed ? 'r' : '.')
                << (board[r][c].hasFlag ? 'f' : '.')
                << ']';
        }
        std::cout << '\n';
    }
}
