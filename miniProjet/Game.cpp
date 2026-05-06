#include "Game.h"
#include "Constants.h"
#include <iostream>

// ─────────────────────────────────────────
//  Constructeur
// ─────────────────────────────────────────
Game::Game()
    : window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Red Chaperon Rouge"),
    state(GameState::MENU),
    timeRemaining(GAME_DURATION),
    totalDistance(0.f)
{
    window.setFramerateLimit(FPS);

    // Police Arial directement depuis Windows - existe sur tous les PC
    font.loadFromFile("font.ttf");
    

    // Donner la police au menu et au HUD
    menu.setFont(font);
    hud.setFont(font);
}

// ─────────────────────────────────────────
//  Boucle principale
// ─────────────────────────────────────────
void Game::run() {
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        processEvents();
        update(deltaTime);
        render();
    }
}

// ─────────────────────────────────────────
//  Gestion des evenements
// ─────────────────────────────────────────
void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {

        if (event.type == sf::Event::Closed)
            window.close();

        if (event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Escape) {
            if (state == GameState::PLAYING)
                state = GameState::MENU;
            else if (state == GameState::MENU)
                window.close();
        }

        if (state == GameState::MENU) {
            menu.handleInput(event);
            if (event.type == sf::Event::KeyPressed &&
                event.key.code == sf::Keyboard::Return) {
                int choice = menu.getSelectedOption();
                if (choice == 0) { reset(); state = GameState::PLAYING; }
                else if (choice == 1) { state = GameState::ABOUT; }
                else if (choice == 2) { window.close(); }
            }
        }

        if (state == GameState::PLAYING)
            player.handleInput(event);

        if ((state == GameState::ABOUT ||
            state == GameState::GAMEOVER ||
            state == GameState::WIN) &&
            event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Return) {
            state = GameState::MENU;
            menu.reset();
        }
    }
}

// ─────────────────────────────────────────
//  Mise a jour
// ─────────────────────────────────────────
void Game::update(float deltaTime) {
    if (state != GameState::PLAYING) return;

    background.update();
    player.update();
    obsManager.update(deltaTime);
    CollisionManager::handleCollisions(player, obsManager);

    totalDistance += deltaTime;
    float progress = totalDistance / GAME_DURATION;

    timeRemaining -= deltaTime;
    if (timeRemaining < 0.f) timeRemaining = 0.f;

    hud.update(timeRemaining, player.getLives(), progress);

    if (timeRemaining <= 0.f) { state = GameState::WIN;      return; }
    if (!player.getIsAlive()) { state = GameState::GAMEOVER; return; }
}

// ─────────────────────────────────────────
//  Rendu
// ─────────────────────────────────────────
void Game::render() {
    window.clear(sf::Color(10, 20, 5));

    switch (state) {
    case GameState::MENU:
        menu.draw(window);
        break;
    case GameState::PLAYING:
        background.draw(window);
        obsManager.draw(window);
        player.draw(window);
        hud.draw(window);
        break;
    case GameState::ABOUT:
        background.draw(window);
        showAbout();
        break;
    case GameState::GAMEOVER:
        background.draw(window);
        player.draw(window);
        showGameOver();
        break;
    case GameState::WIN:
        background.draw(window);
        showWin();
        break;
    }

    window.display();
}

// ─────────────────────────────────────────
//  Ecran A propos
// ─────────────────────────────────────────
void Game::showAbout() {
    sf::RectangleShape overlay(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    overlay.setFillColor(sf::Color(0, 0, 0, 180));
    window.draw(overlay);

    sf::RectangleShape box(sf::Vector2f(660.f, 400.f));
    box.setPosition((WINDOW_WIDTH - 660.f) / 2.f, 130.f);
    box.setFillColor(sf::Color(15, 40, 8));
    box.setOutlineColor(sf::Color(100, 200, 50));
    box.setOutlineThickness(2.f);
    window.draw(box);

    sf::RectangleShape titleBar(sf::Vector2f(660.f, 44.f));
    titleBar.setPosition((WINDOW_WIDTH - 660.f) / 2.f, 130.f);
    titleBar.setFillColor(sf::Color(40, 100, 20));
    window.draw(titleBar);

    drawCenteredText("A PROPOS", 152.f, 22, sf::Color(220, 255, 150));
    drawCenteredText("Atteignez grand-mere avant la fin du temps !",
        200.f, 18, sf::Color(180, 230, 120));
    drawCenteredText("Evitez les obstacles sur votre chemin.",
        230.f, 18, sf::Color(160, 210, 100));
    drawCenteredText("CONTROLES :", 275.f, 18, sf::Color(220, 255, 150));
    drawCenteredText("Z / Fleche HAUT  ->  Sauter",
        305.f, 17, sf::Color(150, 200, 90));
    drawCenteredText("S / Fleche BAS   ->  Se baisser",
        330.f, 17, sf::Color(150, 200, 90));
    drawCenteredText("OBSTACLES :", 375.f, 18, sf::Color(220, 255, 150));
    drawCenteredText("Loup / Piege  ->  au sol    |    Corbeau / Drone  ->  en l'air",
        405.f, 16, sf::Color(150, 200, 90));
    drawCenteredText("[Entree] pour revenir au menu",
        490.f, 16, sf::Color(100, 160, 60));
}

// ─────────────────────────────────────────
//  Ecran Game Over
// ─────────────────────────────────────────
void Game::showGameOver() {
    sf::RectangleShape overlay(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    overlay.setFillColor(sf::Color(0, 0, 0, 170));
    window.draw(overlay);

    sf::RectangleShape box(sf::Vector2f(500.f, 260.f));
    box.setPosition((WINDOW_WIDTH - 500.f) / 2.f, 200.f);
    box.setFillColor(sf::Color(40, 8, 8));
    box.setOutlineColor(sf::Color(200, 50, 50));
    box.setOutlineThickness(2.f);
    window.draw(box);

    drawCenteredText("GAME OVER", 260.f, 52, sf::Color(230, 50, 50));
    drawCenteredText("Le loup a gagne...", 330.f, 22, sf::Color(200, 120, 120));
    drawCenteredText("Vies restantes : 0", 365.f, 18, sf::Color(160, 80, 80));
    drawCenteredText("[Entree] Menu principal",
        420.f, 17, sf::Color(130, 60, 60));
}

// ─────────────────────────────────────────
//  Ecran Victoire
// ─────────────────────────────────────────
void Game::showWin() {
    sf::RectangleShape overlay(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    overlay.setFillColor(sf::Color(0, 0, 0, 140));
    window.draw(overlay);

    sf::RectangleShape box(sf::Vector2f(500.f, 260.f));
    box.setPosition((WINDOW_WIDTH - 500.f) / 2.f, 200.f);
    box.setFillColor(sf::Color(10, 40, 8));
    box.setOutlineColor(sf::Color(100, 220, 50));
    box.setOutlineThickness(2.f);
    window.draw(box);

    drawCenteredText("VICTOIRE !", 255.f, 52, sf::Color(150, 240, 80));
    drawCenteredText("Vous avez atteint grand-mere !",
        330.f, 22, sf::Color(180, 230, 120));
    drawCenteredText("Bravo, le loup est vaincu !",
        362.f, 18, sf::Color(140, 200, 90));
    drawCenteredText("[Entree] Menu principal",
        420.f, 17, sf::Color(100, 160, 60));
}

// ─────────────────────────────────────────
//  Utilitaires texte
// ─────────────────────────────────────────
void Game::drawText(const std::string& str, float x, float y,
    unsigned int size, sf::Color color) {
    sf::Text text;
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setPosition(x, y);
    window.draw(text);
}

void Game::drawCenteredText(const std::string& str, float y,
    unsigned int size, sf::Color color) {
    sf::Text text;
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(color);
    sf::FloatRect bounds = text.getLocalBounds();
    text.setPosition((WINDOW_WIDTH - bounds.width) / 2.f, y);
    window.draw(text);
}

// ─────────────────────────────────────────
//  Reset
// ─────────────────────────────────────────
void Game::reset() {
    timeRemaining = GAME_DURATION;
    totalDistance = 0.f;
    player.reset();
    obsManager.reset();
}