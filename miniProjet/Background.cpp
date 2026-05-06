#include "Background.h"
#include "Constants.h"
#include <cmath>

Background::Background() {
    speeds[0] = 0.5f;
    speeds[1] = 2.0f;
    speeds[2] = 5.0f;

    bool loaded0 = textures[0].loadFromFile("assets/images/bg_sky.png");
    bool loaded1 = textures[1].loadFromFile("assets/images/bg_trees_far.png");
    bool loaded2 = textures[2].loadFromFile("assets/images/bg_trees_near.png");

    useShapes = !(loaded0 && loaded1 && loaded2);

    if (!useShapes) {
        for (int i = 0; i < LAYER_COUNT; i++) {
            textures[i].setRepeated(true);
            layerWidth[i] = (float)textures[i].getSize().x;
            offsetX[i] = 0.f;
            spritesA[i].setTexture(textures[i]);
            spritesA[i].setPosition(0.f, 0.f);
            spritesB[i].setTexture(textures[i]);
            spritesB[i].setPosition(layerWidth[i], 0.f);
        }
    }
    else {
        for (int i = 0; i < LAYER_COUNT; i++) {
            offsetX[i] = 0.f;
            layerWidth[i] = (float)WINDOW_WIDTH;
        }
    }
}

void Background::update() {
    for (int i = 0; i < LAYER_COUNT; i++) {
        offsetX[i] -= speeds[i];
        if (offsetX[i] <= -layerWidth[i])
            offsetX[i] = 0.f;
        if (!useShapes) {
            spritesA[i].setPosition(offsetX[i], 0.f);
            spritesB[i].setPosition(offsetX[i] + layerWidth[i], 0.f);
        }
    }
}

void Background::draw(sf::RenderWindow& window) {
    if (useShapes) {
        drawShapes(window);
        return;
    }
    for (int i = 0; i < LAYER_COUNT; i++) {
        window.draw(spritesA[i]);
        window.draw(spritesB[i]);
    }
}

void Background::drawShapes(sf::RenderWindow& window) {
    // Ciel
    sf::RectangleShape sky(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT * 0.65f));
    sky.setFillColor(sf::Color(15, 30, 10));
    window.draw(sky);

    // Arbres lointains
    float spacingFar = 120.f;
    int   countFar = (int)(WINDOW_WIDTH / spacingFar) + 3;
    for (int i = -1; i < countFar; i++) {
        float x = i * spacingFar + std::fmod(offsetX[1], spacingFar);
        drawTree(window, x, WINDOW_HEIGHT * 0.55f, 0.6f, sf::Color(20, 60, 15));
    }

    // Arbres proches
    float spacingNear = 180.f;
    int   countNear = (int)(WINDOW_WIDTH / spacingNear) + 3;
    for (int i = -1; i < countNear; i++) {
        float x = i * spacingNear + std::fmod(offsetX[2], spacingNear);
        drawTree(window, x, WINDOW_HEIGHT * 0.68f, 1.0f, sf::Color(30, 90, 20));
    }

    // Sol
    sf::RectangleShape ground(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT - GROUND_Y));
    ground.setPosition(0.f, GROUND_Y);
    ground.setFillColor(sf::Color(25, 55, 10));
    window.draw(ground);

    sf::RectangleShape groundLine(sf::Vector2f(WINDOW_WIDTH, 3.f));
    groundLine.setPosition(0.f, GROUND_Y);
    groundLine.setFillColor(sf::Color(60, 120, 30));
    window.draw(groundLine);
}

void Background::drawTree(sf::RenderWindow& window,
    float x, float baseY,
    float scale, sf::Color color)
{
    float treeH = 140.f * scale;
    float treeW = 70.f * scale;

    sf::RectangleShape trunk(sf::Vector2f(12.f * scale, 30.f * scale));
    trunk.setFillColor(sf::Color(60, 35, 10));
    trunk.setPosition(x - 6.f * scale, baseY - 30.f * scale);
    window.draw(trunk);

    sf::ConvexShape tree;
    tree.setPointCount(3);
    tree.setPoint(0, sf::Vector2f(x, baseY - treeH));
    tree.setPoint(1, sf::Vector2f(x - treeW / 2.f, baseY - 30.f * scale));
    tree.setPoint(2, sf::Vector2f(x + treeW / 2.f, baseY - 30.f * scale));
    tree.setFillColor(color);
    window.draw(tree);
}