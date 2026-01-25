#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cctype>
#include "buttons.hpp"   // your Button class
#include "logic.hpp"     // your Logic class

std::vector<Button> drawButtons(sf::Font& font);

int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 800), "SFML Calculator");

    sf::Font font;
    if (!font.loadFromFile("Roboto.ttf"))
    {
        // fallback or early exit
        return -1;
    }

    std::vector<Button> buttons = drawButtons(font);
    Logic logic;

    // display text (top area)
    sf::Text displayText;
    displayText.setFont(font);
    displayText.setCharacterSize(48);
    displayText.setFillColor(sf::Color::White);
    displayText.setPosition(50.f, 30.f);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mousePosition(
                    static_cast<float>(event.mouseButton.x),
                    static_cast<float>(event.mouseButton.y)
                );

                for (Button &btn : buttons)
                {
                    if (btn.isClicked(mousePosition))
                    {
                        std::string label = btn.getTextString();
                        // std::cout << "Button clicked: " << btn.getTextString() << "\n";
                        if (label.size() == 1 && std::isdigit(static_cast<unsigned char>(label[0])))
                        {
                            logic.pressDigit(label[0] - '0');
                        }
                        else if (label == "+" || label == "-" || label == "*" || label == "/")
                        {
                            logic.pressOperator(label[0]);
                        }
                        else if (label == "=")
                        {
                            logic.pressEquals();
                        }
                        else if (label == "AC")
                        {
                            logic.pressClear();
                        }
                        else if (label == "sin( )")
                        {
                            logic.pressSin();
                        }
                        else if (label == "cos( )")
                        {
                            logic.pressCos();
                        }
                        else if (label == "tan( )")
                        {
                            logic.pressTan();
                        }

                        break; // stop after first matched button
                    }
                }
            }
        }

        // update display from logic
        displayText.setString(logic.getDisplayText());

        // draw
        window.clear(sf::Color::Black);
        window.draw(displayText);
        for (auto &btn : buttons)
            btn.draw(window);
        window.display();
    }

    return 0;
}


std::vector<Button> drawButtons(sf::Font& font)
{
    std::vector<Button> buttons;
    const sf::Vector2f btnSize(80.f, 60.f);
    const float startX = 50.f;
    const float startY = 150.f;
    const float gapX = 100.f;
    const float gapY = 90.f;

    // digits 1..9 in a 3x3 grid
    for (int i = 1; i <= 9; ++i)
    {
        float x = startX + ((i - 1) % 3) * gapX;
        float y = startY  + ((i - 1) / 3) * gapY;
        buttons.emplace_back(sf::Vector2f(x, y), btnSize, font, std::to_string(i));
    }

    // zero centered under the grid
    buttons.emplace_back(sf::Vector2f(startX + gapX, startY + 3.f * gapY), btnSize, font, "0");
    buttons.emplace_back(sf::Vector2f(50, 420), btnSize, font, "=");
    buttons.emplace_back(sf::Vector2f(250, 420), btnSize, font, "AC");
    
    // operators and AC (match the handler)
    std::vector<std::string> ops = { "+", "-", "*", "/"};
    float opX = startX + 3.f * gapX + 20.f;
    float opY = startY;
    for (const auto &op : ops)
    {
        buttons.emplace_back(sf::Vector2f(opX, opY), btnSize, font, op);
        opY += gapY;
    }

    // trig buttons (match your handler labels)
    std::vector<std::string> trigs = { "sin( )", "cos( )", "tan( )" };
    float trigX = opX + btnSize.x + 20.f;
    float trigY = startY;
    for (const auto &t : trigs)
    {
        buttons.emplace_back(sf::Vector2f(trigX, trigY), btnSize, font, t);
        trigY += gapY;
    }

    return buttons;
}
