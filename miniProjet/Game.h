#pragma once

#include <SFML/Graphics.hpp>
#include "Menu.h"
#include "Background.h"
#include "Player.h"
#include "ObstacleManager.h"
#include "CollisionManager.h"
#include "HUD.h"

enum class GameState {
    MENU,
    PLAYING,
    ABOUT,
    GAMEOVER,
    WIN
};

class Game {
public:
    Game();
    void run();

private:
    sf::RenderWindow window;
    GameState        state;

    Menu             menu;
    Background       background;
    Player           player;
    ObstacleManager  obsManager;
    HUD              hud;

    sf::Clock        clock;
    float            timeRemaining;
    float            totalDistance;

    sf::Font         font;

    void processEvents();
    void update(float deltaTime);
    void render();
    void showAbout();
    void showGameOver();
    void showWin();
    void reset();

    void drawText(const std::string& str, float x, float y,
        unsigned int size, sf::Color color);
    void drawCenteredText(const std::string& str, float y,
        unsigned int size, sf::Color color);
};