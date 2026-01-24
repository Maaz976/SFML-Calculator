#ifndef BUTTONS_HPP
#define BUTTONS_HPP

#include<SFML/Graphics.hpp>
#include<vector>
#include<string>

class Button
{
    private:
        sf::RectangleShape shape;
        sf::Text text;
    public:
        Button(sf::Vector2f position, sf::Vector2f size, sf::Font &font, const std::string& label );
        void draw(sf::RenderWindow &window);
        const std::string getTextString();
        bool isClicked(sf::Vector2f mousePosition);
        
};

#endif