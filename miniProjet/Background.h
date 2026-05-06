#pragma once

#include <SFML/Graphics.hpp>

const int LAYER_COUNT = 3;

class Background {
public:
    Background();
    void update();
    void draw(sf::RenderWindow& window);

private:
    sf::Texture         textures[LAYER_COUNT];
    sf::Sprite          spritesA[LAYER_COUNT];
    sf::Sprite          spritesB[LAYER_COUNT];
    float               speeds[LAYER_COUNT];
    float               offsetX[LAYER_COUNT];
    float               layerWidth[LAYER_COUNT];
    bool                useShapes;

    void drawShapes(sf::RenderWindow& window);
    void drawTree(sf::RenderWindow& window, float x, float y,
        float scale, sf::Color color);
};