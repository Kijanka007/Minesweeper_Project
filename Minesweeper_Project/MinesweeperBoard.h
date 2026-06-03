#pragma once

#include <array>

enum GameMode { DEBUG, EASY, NORMAL, HARD };
enum GameState { RUNNING, FINISHED_WIN, FINISHED_LOSS };

struct Field
{
    bool hasMine = false;
    bool hasFlag = false;
    bool isRevealed = false;
};

class MinesweeperBoard
{
private:
    static constexpr int MAX_SIZE = 100;

    Field board[MAX_SIZE][MAX_SIZE];
    int width = 0;       // number of columns
    int height = 0;      // number of rows
    int mineCount = 0;
    GameMode mode = EASY;
    GameState state = RUNNING;
    bool firstAction = true;

    bool isInside(int row, int col) const;
    void clearBoard();
    void initializeFields();
    void placeDebugMines();
    void placeRandomMines(int minesToPlace);
    void moveMineFrom(int row, int col);
    void updateWinState();
    void revealEmptyArea(int row, int col);

public:
    MinesweeperBoard();
    MinesweeperBoard(int width, int height, GameMode mode);

    int getBoardWidth() const;
    int getBoardHeight() const;
    int getMineCount() const;
    int getFlagCount() const;
    bool hasMineAt(int row, int col) const;

    int countMines(int row, int col) const;
    bool hasFlag(int row, int col) const;
    void toggleFlag(int row, int col);
    void revealField(int row, int col);
    bool isRevealed(int row, int col) const;
    GameState getGameState() const;
    char getFieldInfo(int row, int col) const;

    void debug_display() const;
};
