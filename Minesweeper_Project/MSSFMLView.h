#pragma once

#include "MinesweeperBoard.h"
#include <SFML/Graphics.hpp>
#include <string>

class MSSFMLView
{
private:
    MinesweeperBoard& board;

    int tileSize = 28;
    int frame = 16;
    int topPanelHeight = 86;
    int boardLeft = 24;
    int boardTop = 112;

    sf::Font font;
    bool fontLoaded = false;

    sf::Color classicGrey{ 192, 192, 192 };
    sf::Color lightEdge{ 255, 255, 255 };
    sf::Color darkEdge{ 128, 128, 128 };
    sf::Color darkestEdge{ 64, 64, 64 };

    void drawOuterFrame(sf::RenderWindow& window);
    void drawBevel(sf::RenderWindow& window, float x, float y, float w, float h, bool raised, float thickness = 3.0f);
    void drawHiddenTile(sf::RenderWindow& window, int row, int col, bool hover);
    void drawRevealedTile(sf::RenderWindow& window, int row, int col);
    void drawFlag(sf::RenderWindow& window, float x, float y);
    void drawMine(sf::RenderWindow& window, float x, float y, bool exploded);
    void drawNumber(sf::RenderWindow& window, int value, float x, float y);
    void drawSevenSegmentCounter(sf::RenderWindow& window, int value, float x, float y);
    void drawSmiley(sf::RenderWindow& window, float x, float y);

public:
    explicit MSSFMLView(MinesweeperBoard& board);

    int getTileSize() const;
    int getBoardLeft() const;
    int getBoardTop() const;
    int getBoardPixelWidth() const;
    int getBoardPixelHeight() const;
    int getWindowWidth() const;
    int getWindowHeight() const;

    // kept for compatibility with older controller code
    int getMargin() const;

    bool loadFont(const std::string& path);
    void draw(sf::RenderWindow& window, bool debug, int hoverRow = -1, int hoverCol = -1, int elapsedSeconds = 0);
    void display(const bool& debug);
};
