#pragma once

#include <SFML/Graphics.hpp>

class HUD {
public:
    HUD();

    void setFont(sf::Font& font);   // appele depuis Game
    void update(float timeRemaining, int lives, float progress);
    void draw(sf::RenderWindow& window);

private:
    sf::Font* font;
    bool                fontReady;

    // Barres
    sf::RectangleShape  timerBg, timerFill;
    sf::RectangleShape  lifeBg, lifeFill;
    sf::RectangleShape  progBg, progFill;

    // Coeurs
    sf::CircleShape     hearts[2];

    // Valeurs
    float   currentTime;
    int     currentLives;
    float   currentProgress;

    static const float BAR_W;
    static const float BAR_H;

    void drawLabel(sf::RenderWindow& w, const std::string& str,
        float x, float y, unsigned int size, sf::Color color);
};