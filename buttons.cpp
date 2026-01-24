#include "buttons.hpp"

Button::Button(sf::Vector2f position, sf::Vector2f size, sf::Font &font, const std::string &label)
{
    //Button Shape Settings
    shape.setPosition(position);
    shape.setSize(size);
    shape.setFillColor(sf::Color::Black);
    // shape.setOutlineThickness(1.f);
    // shape.setOutlineColor(sf::Color::White);


    //Text Settings
    sf::FloatRect rect = text.getLocalBounds();
    text.setString(label);
    
    text.setFont(font);
    text.setCharacterSize(20);
    text.setOutlineColor(sf::Color::White);
    text.setOutlineThickness(1.f);
    text.setFillColor(sf::Color::White);
    text.setOrigin(rect.left + rect.width/2.f, rect.top + rect.height/2.f );
    text.setPosition(position.x+size.x/2.f, position.y+size.y/2.f );
}

void Button::draw(sf::RenderWindow &window)
{
    window.draw(shape);
    window.draw(text);
}

const std::string Button::getTextString() 
{
    return text.getString();
}


bool Button::isClicked(sf::Vector2f mousePosition)
{
    return shape.getGlobalBounds().contains(mousePosition);
}