#include "MSSFMLController.h"

#include <SFML/Graphics.hpp>

MSSFMLController::MSSFMLController(MSSFMLView& v, MinesweeperBoard& b)
    : view(v), board(b)
{
}

bool MSSFMLController::mouseToBoard(int mouseX, int mouseY, int& row, int& col) const
{
    const int x = mouseX - view.getBoardLeft();
    const int y = mouseY - view.getBoardTop();

    if (x < 0 || y < 0)
        return false;

    col = x / view.getTileSize();
    row = y / view.getTileSize();

    return row >= 0 && row < board.getBoardHeight() && col >= 0 && col < board.getBoardWidth();
}

bool MSSFMLController::mouseOnSmiley(int mouseX, int mouseY) const
{
    const int buttonSize = 44;
    const int left = view.getWindowWidth() / 2 - buttonSize / 2;
    const int top = 32;

    return mouseX >= left && mouseX <= left + buttonSize &&
        mouseY >= top && mouseY <= top + buttonSize;
}

bool MSSFMLController::play(bool debug)
{
    sf::RenderWindow window(sf::VideoMode({ static_cast<unsigned>(view.getWindowWidth()), static_cast<unsigned>(view.getWindowHeight()) }), "Minesweeper");
    window.setVerticalSyncEnabled(true);

    sf::Clock gameClock;
    int hoverRow = -1;
    int hoverCol = -1;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* moved = event->getIf<sf::Event::MouseMoved>())
            {
                if (!mouseToBoard(moved->position.x, moved->position.y, hoverRow, hoverCol))
                {
                    hoverRow = -1;
                    hoverCol = -1;
                }
            }

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left &&
                    mouseOnSmiley(mouse->position.x, mouse->position.y))
                {
                    window.close();
                    return true;
                }

                int row = 0;
                int col = 0;
                if (mouseToBoard(mouse->position.x, mouse->position.y, row, col))
                {
                    if (mouse->button == sf::Mouse::Button::Left)
                        board.revealField(row, col);
                    else if (mouse->button == sf::Mouse::Button::Right)
                        board.toggleFlag(row, col);
                }
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::D)
                    debug = !debug;
            }
        }

        int seconds = 0;
        if (board.getGameState() == RUNNING)
            seconds = static_cast<int>(gameClock.getElapsedTime().asSeconds());

        view.draw(window, debug, hoverRow, hoverCol, seconds);

        if (board.getGameState() == FINISHED_WIN)
            window.setTitle("Minesweeper - YOU WON");
        else if (board.getGameState() == FINISHED_LOSS)
            window.setTitle("Minesweeper - YOU LOST");
        else
            window.setTitle("Minesweeper");
    }

    return false;
}