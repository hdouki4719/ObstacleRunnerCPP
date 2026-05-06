#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Menu {
public:
    Menu();

    void setFont(sf::Font& font);   // appele depuis Game
    void handleInput(const sf::Event& event);
    void draw(sf::RenderWindow& window);
    int  getSelectedOption() const;
    void reset();

private:
    sf::Font* font;
    bool                   fontReady;

    sf::Text               title;
    sf::Text               subtitle;
    std::vector<sf::Text>  options;
    int                    selectedIndex;

    sf::RectangleShape     background;
    sf::RectangleShape     selector;
    sf::RectangleShape     titleBar;

    sf::Color              colorNormal;
    sf::Color              colorSelected;

    void buildTexts();
    void centerText(sf::Text& text, float y);
};