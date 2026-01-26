#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cctype>
#include "buttons.hpp"
#include "logic.hpp"

// Layout ratios
const float LEFT_MARGIN_RATIO     = 0.05f;
const float TOP_MARGIN_RATIO      = 0.08f; // top area for display
const float GAP_X_RATIO           = 0.12f;
const float GAP_Y_RATIO           = 0.11f;
const float BUTTON_WIDTH_RATIO    = 0.12f;
const float BUTTON_HEIGHT_RATIO   = 0.10f;
const float DISPLAY_HEIGHT_RATIO  = 0.08f; // font size for display (relative to window height)

std::vector<Button> createButtons(const sf::Vector2u &winSize, sf::Font &font);


int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 800), "SFML Calculator");
    window.setVerticalSyncEnabled(true);

    sf::Font font;
    if (!font.loadFromFile("Roboto.ttf"))
        return -1;

    Logic logic;

    // Track last window size so we can rebuild UI only when needed
    sf::Vector2u lastSize = window.getSize();
    std::vector<Button> buttons = createButtons(lastSize, font);

    while (window.isOpen())
    {
        sf::Event event;
        // Poll events but we will handle mouse clicks using event-based MouseButtonPressed
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::Resized)
            {
                // update view so coordinates remain consistent after resize
                window.setView(sf::View(sf::FloatRect(0.f, 0.f,
                    static_cast<float>(event.size.width),
                    static_cast<float>(event.size.height))));
            }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mousePosition(static_cast<float>(event.mouseButton.x),
                                           static_cast<float>(event.mouseButton.y));
                for (Button &btn : buttons)
                {
                    if (btn.isClicked(mousePosition))
                    {
                        std::string label = btn.getTextString();
                        if (label.size() == 1 && std::isdigit(static_cast<unsigned char>(label[0])))
                            logic.pressDigit(label[0] - '0');
                        else if (label == "+" || label == "-" || label == "*" || label == "/")
                            logic.pressOperator(label[0]);
                        else if (label == "=")
                            logic.pressEquals();
                        else if (label == "AC")
                            logic.pressClear();
                        else if (label == "sin( )")
                            logic.pressSin();
                        else if (label == "cos( )")
                            logic.pressCos();
                        else if (label == "tan( )")
                            logic.pressTan();

                        break; // one click -> one action
                    }
                }
            }
        } // end pollEvent

        // Recreate UI only when window size changed (cheaper than every frame)
        sf::Vector2u winSize = window.getSize();
        if (winSize != lastSize)
        {
            buttons = createButtons(winSize, font);
            lastSize = winSize;
        }

        // Create and layout display text (scaled and right-aligned)
        sf::Text displayText;
        displayText.setFont(font);
        unsigned int displayCharSize = std::max(12u, static_cast<unsigned int>(DISPLAY_HEIGHT_RATIO * winSize.y));
        displayText.setCharacterSize(displayCharSize);
        displayText.setFillColor(sf::Color::White);
        displayText.setString(logic.getDisplayText());

        // Right-align the display text to the right margin (leave LEFT_MARGIN_RATIO as right margin)
        sf::FloatRect bounds = displayText.getLocalBounds();
        displayText.setOrigin(bounds.left + bounds.width, bounds.top); // origin at right edge
        displayText.setPosition(winSize.x * (1.f - LEFT_MARGIN_RATIO), winSize.y * (TOP_MARGIN_RATIO / 2.f));

        window.clear(sf::Color::Black);
        window.draw(displayText);
        for (auto &btn : buttons)
            btn.draw(window);
        window.display();
    }

    return 0;
}


std::vector<Button> createButtons(const sf::Vector2u &winSize, sf::Font &font)
{
    std::vector<Button> buttons;

    float startX = LEFT_MARGIN_RATIO * winSize.x;
    float startY = (TOP_MARGIN_RATIO + DISPLAY_HEIGHT_RATIO) * winSize.y; //place buttons below display
    float gapX = GAP_X_RATIO * winSize.x;
    float gapY = GAP_Y_RATIO * winSize.y;
    sf::Vector2f btnSize(winSize.x * BUTTON_WIDTH_RATIO, winSize.y * BUTTON_HEIGHT_RATIO);

    //Digits 1..9 (3x3)
    for (int i = 1; i <= 9; ++i)
    {
        float x = startX + ((i - 1) % 3) * gapX;
        float y = startY + ((i - 1) / 3) * gapY;
        buttons.emplace_back(sf::Vector2f(x, y), btnSize, font, std::to_string(i));
    }

    //0, =, AC (two rows below)
    buttons.emplace_back(sf::Vector2f(startX + gapX, startY + 3.f * gapY), btnSize, font, "0");
    buttons.emplace_back(sf::Vector2f(startX, startY + 3.f * gapY), btnSize, font, "=");
    buttons.emplace_back(sf::Vector2f(startX + 2.f * gapX, startY + 3.f * gapY), btnSize, font, "AC");

    //Operators column
    std::vector<std::string> ops = { "+", "-", "*", "/" };
    for (int i = 0; i < (int)ops.size(); ++i)
    {
        float x = startX + 3.f * gapX;
        float y = startY + i * gapY;
        buttons.emplace_back(sf::Vector2f(x, y), btnSize, font, ops[i]);
    }

    std::vector<std::string> trigs = { "sin( )", "cos( )", "tan( )" };// Trig column (one more column to the right)
    for (int i = 0; i < (int)trigs.size(); ++i)
    {
        float x = startX + 4.f * gapX;
        float y = startY + i * gapY;
        buttons.emplace_back(sf::Vector2f(x, y), btnSize, font, trigs[i]);
    }

    return buttons;
}
