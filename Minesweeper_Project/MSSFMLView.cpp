#include "MSSFMLView.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

MSSFMLView::MSSFMLView(MinesweeperBoard& b)
    : board(b)
{
    fontLoaded = loadFont("fonts/arialbd.ttf");
}

int MSSFMLView::getTileSize() const { return tileSize; }
int MSSFMLView::getBoardLeft() const { return boardLeft; }
int MSSFMLView::getBoardTop() const { return boardTop; }
int MSSFMLView::getBoardPixelWidth() const { return board.getBoardWidth() * tileSize; }
int MSSFMLView::getBoardPixelHeight() const { return board.getBoardHeight() * tileSize; }
int MSSFMLView::getWindowWidth() const { return boardLeft + getBoardPixelWidth() + frame + 8; }
int MSSFMLView::getWindowHeight() const { return boardTop + getBoardPixelHeight() + frame + 8; }
int MSSFMLView::getMargin() const { return boardLeft; }

bool MSSFMLView::loadFont(const std::string& path)
{
    return font.openFromFile(path);
}

void MSSFMLView::drawBevel(sf::RenderWindow& window, float x, float y, float w, float h, bool raised, float thickness)
{
    const sf::Color topLeft = raised ? lightEdge : darkestEdge;
    const sf::Color bottomRight = raised ? darkestEdge : lightEdge;
    const sf::Color midBottom = raised ? darkEdge : classicGrey;

    sf::RectangleShape top(sf::Vector2f(w, thickness));
    top.setPosition({ x, y });
    top.setFillColor(topLeft);
    window.draw(top);

    sf::RectangleShape left(sf::Vector2f(thickness, h));
    left.setPosition({ x, y });
    left.setFillColor(topLeft);
    window.draw(left);

    sf::RectangleShape bottom(sf::Vector2f(w, thickness));
    bottom.setPosition({ x, y + h - thickness });
    bottom.setFillColor(bottomRight);
    window.draw(bottom);

    sf::RectangleShape right(sf::Vector2f(thickness, h));
    right.setPosition({ x + w - thickness, y });
    right.setFillColor(bottomRight);
    window.draw(right);

    if (thickness >= 3.0f)
    {
        sf::RectangleShape bottom2(sf::Vector2f(w - 2.0f, 1.0f));
        bottom2.setPosition({ x + 1.0f, y + h - thickness - 1.0f });
        bottom2.setFillColor(midBottom);
        window.draw(bottom2);

        sf::RectangleShape right2(sf::Vector2f(1.0f, h - 2.0f));
        right2.setPosition({ x + w - thickness - 1.0f, y + 1.0f });
        right2.setFillColor(midBottom);
        window.draw(right2);
    }
}

void MSSFMLView::drawOuterFrame(sf::RenderWindow& window)
{
    window.clear(classicGrey);

    sf::RectangleShape background(sf::Vector2f(static_cast<float>(getWindowWidth()), static_cast<float>(getWindowHeight())));
    background.setFillColor(classicGrey);
    window.draw(background);

    drawBevel(window, 6.0f, 6.0f, static_cast<float>(getWindowWidth() - 12), static_cast<float>(getWindowHeight() - 12), true, 4.0f);

    const float panelX = static_cast<float>(frame);
    const float panelY = static_cast<float>(frame);
    const float panelW = static_cast<float>(getWindowWidth() - 2 * frame);
    const float panelH = static_cast<float>(topPanelHeight - 24);

    sf::RectangleShape topPanel({ panelW, panelH });
    topPanel.setPosition({ panelX, panelY });
    topPanel.setFillColor(classicGrey);
    window.draw(topPanel);
    drawBevel(window, panelX, panelY, panelW, panelH, false, 4.0f);

    const float boardFrameX = static_cast<float>(boardLeft - 5);
    const float boardFrameY = static_cast<float>(boardTop - 5);
    const float boardFrameW = static_cast<float>(getBoardPixelWidth() + 10);
    const float boardFrameH = static_cast<float>(getBoardPixelHeight() + 10);
    sf::RectangleShape boardPanel({ boardFrameW, boardFrameH });
    boardPanel.setPosition({ boardFrameX, boardFrameY });
    boardPanel.setFillColor(classicGrey);
    window.draw(boardPanel);
    drawBevel(window, boardFrameX, boardFrameY, boardFrameW, boardFrameH, false, 4.0f);
}

void MSSFMLView::drawHiddenTile(sf::RenderWindow& window, int row, int col, bool hover)
{
    const float x = static_cast<float>(boardLeft + col * tileSize);
    const float y = static_cast<float>(boardTop + row * tileSize);

    sf::RectangleShape tile(sf::Vector2f(static_cast<float>(tileSize), static_cast<float>(tileSize)));
    tile.setPosition({ x, y });
    tile.setFillColor(hover ? sf::Color(210, 210, 210) : classicGrey);
    window.draw(tile);
    drawBevel(window, x, y, static_cast<float>(tileSize), static_cast<float>(tileSize), true, 3.0f);
}

void MSSFMLView::drawRevealedTile(sf::RenderWindow& window, int row, int col)
{
    const float x = static_cast<float>(boardLeft + col * tileSize);
    const float y = static_cast<float>(boardTop + row * tileSize);

    sf::RectangleShape tile(sf::Vector2f(static_cast<float>(tileSize), static_cast<float>(tileSize)));
    tile.setPosition({ x, y });
    tile.setFillColor(classicGrey);
    tile.setOutlineColor(darkEdge);
    tile.setOutlineThickness(1.0f);
    window.draw(tile);
}

void MSSFMLView::drawFlag(sf::RenderWindow& window, float x, float y)
{
    sf::RectangleShape pole({ 2.5f, tileSize * 0.52f });
    pole.setPosition({ x + tileSize * 0.47f, y + tileSize * 0.22f });
    pole.setFillColor(sf::Color::Black);
    window.draw(pole);

    sf::ConvexShape flag;
    flag.setPointCount(3);
    flag.setPoint(0, { x + tileSize * 0.47f, y + tileSize * 0.20f });
    flag.setPoint(1, { x + tileSize * 0.47f, y + tileSize * 0.48f });
    flag.setPoint(2, { x + tileSize * 0.18f, y + tileSize * 0.34f });
    flag.setFillColor(sf::Color::Red);
    window.draw(flag);

    sf::RectangleShape base({ tileSize * 0.45f, 3.0f });
    base.setPosition({ x + tileSize * 0.30f, y + tileSize * 0.74f });
    base.setFillColor(sf::Color::Black);
    window.draw(base);
}

void MSSFMLView::drawMine(sf::RenderWindow& window, float x, float y, bool exploded)
{
    if (exploded)
    {
        sf::RectangleShape bg({ static_cast<float>(tileSize), static_cast<float>(tileSize) });
        bg.setPosition({ x, y });
        bg.setFillColor(sf::Color(220, 0, 0));
        window.draw(bg);
    }

    sf::CircleShape mine(tileSize * 0.24f);
    mine.setOrigin({ tileSize * 0.24f, tileSize * 0.24f });
    mine.setPosition({ x + tileSize * 0.50f, y + tileSize * 0.53f });
    mine.setFillColor(sf::Color::Black);
    window.draw(mine);

    for (int i = 0; i < 8; ++i)
    {
        const float angle = static_cast<float>(i) * 3.14159f / 4.0f;
        sf::RectangleShape spike({ tileSize * 0.32f, 2.0f });
        spike.setOrigin({ 0.0f, 1.0f });
        spike.setPosition({ x + tileSize * 0.50f, y + tileSize * 0.53f });
        spike.setRotation(sf::degrees(angle * 180.0f / 3.14159f));
        spike.setFillColor(sf::Color::Black);
        window.draw(spike);
    }

    sf::CircleShape shine(tileSize * 0.05f);
    shine.setPosition({ x + tileSize * 0.40f, y + tileSize * 0.40f });
    shine.setFillColor(sf::Color::White);
    window.draw(shine);
}

void MSSFMLView::drawNumber(sf::RenderWindow& window, int value, float x, float y)
{
    if (!fontLoaded || value < 1 || value > 8)
        return;

    static const sf::Color colors[9] = {
        sf::Color::Black,
        sf::Color(0, 0, 255),
        sf::Color(0, 128, 0),
        sf::Color(255, 0, 0),
        sf::Color(0, 0, 128),
        sf::Color(128, 0, 0),
        sf::Color(0, 128, 128),
        sf::Color::Black,
        sf::Color(128, 128, 128)
    };

    sf::Text text(font);
    text.setString(std::to_string(value));
    text.setCharacterSize(static_cast<unsigned>(tileSize * 0.82f));
    text.setStyle(sf::Text::Bold);
    text.setFillColor(colors[value]);

    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text.setPosition({ x + tileSize * 0.50f, y + tileSize * 0.49f });
    window.draw(text);
}

void MSSFMLView::drawSevenSegmentCounter(sf::RenderWindow& window, int value, float x, float y)
{
    value = std::clamp(value, -99, 999);
    std::ostringstream ss;
    ss << std::setw(3) << std::setfill('0') << std::abs(value);
    std::string digits = ss.str();
    if (value < 0)
        digits[0] = '-';

    sf::RectangleShape box({ 84.0f, 42.0f });
    box.setPosition({ x, y });
    box.setFillColor(sf::Color::Black);
    window.draw(box);
    drawBevel(window, x - 2.0f, y - 2.0f, 88.0f, 46.0f, false, 2.0f);

    if (!fontLoaded)
        return;

    sf::Text text(font);
    text.setString(digits);
    text.setCharacterSize(34);
    text.setStyle(sf::Text::Bold);
    text.setFillColor(sf::Color(255, 0, 0));
    text.setPosition({ x + 7.0f, y - 2.0f });
    window.draw(text);
}

void MSSFMLView::drawSmiley(sf::RenderWindow& window, float x, float y)
{
    sf::RectangleShape button({ 44.0f, 44.0f });
    button.setPosition({ x, y });
    button.setFillColor(classicGrey);
    window.draw(button);
    drawBevel(window, x, y, 44.0f, 44.0f, true, 3.0f);

    sf::CircleShape face(15.0f);
    face.setPosition({ x + 7.0f, y + 7.0f });
    face.setFillColor(sf::Color::Yellow);
    face.setOutlineColor(sf::Color::Black);
    face.setOutlineThickness(1.5f);
    window.draw(face);

    sf::CircleShape eye(2.2f);
    eye.setFillColor(sf::Color::Black);
    eye.setPosition({ x + 17.0f, y + 18.0f });
    window.draw(eye);
    eye.setPosition({ x + 27.0f, y + 18.0f });
    window.draw(eye);

    sf::VertexArray mouth(sf::PrimitiveType::LineStrip, 7);
    for (int i = 0; i < 7; ++i)
    {
        const float t = static_cast<float>(i) / 6.0f;
        const float px = x + 16.0f + t * 14.0f;
        const float py = y + 27.0f + std::sin(t * 3.14159f) * 4.0f;
        mouth[i].position = { px, py };
        mouth[i].color = sf::Color::Black;
    }
    window.draw(mouth);
}

void MSSFMLView::draw(sf::RenderWindow& window, bool debug, int hoverRow, int hoverCol, int elapsedSeconds)
{
    drawOuterFrame(window);

    const int remainingMines = board.getMineCount() - board.getFlagCount();
    drawSevenSegmentCounter(window, remainingMines, 34.0f, 34.0f);
    drawSevenSegmentCounter(window, elapsedSeconds, static_cast<float>(getWindowWidth() - 118), 34.0f);
    drawSmiley(window, static_cast<float>(getWindowWidth()) / 2.0f - 22.0f, 32.0f);

    for (int r = 0; r < board.getBoardHeight(); ++r)
    {
        for (int c = 0; c < board.getBoardWidth(); ++c)
        {
            const float x = static_cast<float>(boardLeft + c * tileSize);
            const float y = static_cast<float>(boardTop + r * tileSize);
            const char info = board.getFieldInfo(r, c);
            const bool showDebugMine = debug && board.hasMineAt(r, c) && info == '_';
            const bool hover = (r == hoverRow && c == hoverCol && info == '_');

            if (info == '_' && !showDebugMine)
            {
                drawHiddenTile(window, r, c, hover);
            }
            else
            {
                drawRevealedTile(window, r, c);

                if (showDebugMine)
                    drawMine(window, x, y, false);
                else if (info == 'F')
                {
                    drawHiddenTile(window, r, c, hover);
                    drawFlag(window, x, y);
                }
                else if (info == 'x')
                    drawMine(window, x, y, true);
                else if (info >= '1' && info <= '8')
                    drawNumber(window, info - '0', x, y);
            }
        }
    }

    window.display();
}

void MSSFMLView::display(const bool& debug)
{
    sf::RenderWindow window(sf::VideoMode({ static_cast<unsigned>(getWindowWidth()), static_cast<unsigned>(getWindowHeight()) }), "Minesweeper");
    window.setVerticalSyncEnabled(true);

    sf::Clock clock;
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        draw(window, debug, -1, -1, static_cast<int>(clock.getElapsedTime().asSeconds()));
    }
}
