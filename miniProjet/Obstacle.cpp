#include "Obstacle.h"
#include "Constants.h"

// ─────────────────────────────────────────
//  Constructeur
// ─────────────────────────────────────────
Obstacle::Obstacle(ObstacleType type, float speed)
    : type(type), speed(speed), active(true)
{
    x = (float)WINDOW_WIDTH + 20.f;
    initByType();
}

// ─────────────────────────────────────────
//  Initialisation selon le type
// ─────────────────────────────────────────
void Obstacle::initByType() {

    // On calcule le sol directement depuis la fenetre
    // GROUND_Y = ligne du sol = 560 par defaut dans Constants.h
    float groundLine = GROUND_Y;

    switch (type) {

    case ObstacleType::WOLF:
        width = 60.f;
        height = 70.f;
        y = groundLine - height;   // pose sur le sol
        shape.setFillColor(sf::Color(100, 70, 100));
        detail.setFillColor(sf::Color(140, 100, 140));
        break;

    case ObstacleType::TRAP:
        width = 40.f;
        height = 35.f;
        y = groundLine - height;   // pose sur le sol
        shape.setFillColor(sf::Color(160, 110, 20));
        detail.setFillColor(sf::Color(210, 150, 40));
        break;

    case ObstacleType::CROW:
        width = 55.f;
        height = 35.f;
        // En l'air : au-dessus de la hauteur de saut du joueur
        y = groundLine - NORMAL_HEIGHT - 50.f;
        shape.setFillColor(sf::Color(40, 40, 40));
        detail.setFillColor(sf::Color(80, 80, 80));
        break;

    case ObstacleType::DRONE:
        width = 75.f;
        height = 28.f;
        // En l'air : un peu plus bas que le corbeau
        y = groundLine - NORMAL_HEIGHT - 10.f;
        shape.setFillColor(sf::Color(50, 50, 140));
        detail.setFillColor(sf::Color(90, 90, 220));
        break;
    }

    shape.setSize(sf::Vector2f(width, height));
    shape.setPosition(x, y);
    shape.setOutlineColor(sf::Color(255, 255, 255, 60));
    shape.setOutlineThickness(1.f);

    detail.setSize(sf::Vector2f(width * 0.5f, height * 0.35f));
    detail.setPosition(x + width * 0.25f, y + height * 0.15f);
}

// ─────────────────────────────────────────
//  Mise a jour (deplacement vers la gauche)
// ─────────────────────────────────────────
void Obstacle::update() {
    if (!active) return;

    x -= speed;
    shape.setPosition(x, y);
    detail.setPosition(x + width * 0.25f, y + height * 0.15f);
}

// ─────────────────────────────────────────
//  Dessin
// ─────────────────────────────────────────
void Obstacle::draw(sf::RenderWindow& window) {
    if (!active) return;

    window.draw(shape);
    window.draw(detail);

    switch (type) {

    case ObstacleType::WOLF: {
        // Oreilles
        sf::RectangleShape ear1(sf::Vector2f(14.f, 20.f));
        ear1.setPosition(x + 8.f, y - 16.f);
        ear1.setFillColor(sf::Color(100, 70, 100));
        window.draw(ear1);

        sf::RectangleShape ear2(sf::Vector2f(14.f, 20.f));
        ear2.setPosition(x + width - 22.f, y - 16.f);
        ear2.setFillColor(sf::Color(100, 70, 100));
        window.draw(ear2);

        // Yeux rouges
        sf::RectangleShape eye(sf::Vector2f(10.f, 7.f));
        eye.setPosition(x + 12.f, y + 16.f);
        eye.setFillColor(sf::Color(230, 30, 30));
        window.draw(eye);

        sf::RectangleShape eye2(sf::Vector2f(10.f, 7.f));
        eye2.setPosition(x + width - 22.f, y + 16.f);
        eye2.setFillColor(sf::Color(230, 30, 30));
        window.draw(eye2);
        break;
    }

    case ObstacleType::TRAP: {
        // Dents du piege
        for (int i = 0; i < 4; i++) {
            sf::ConvexShape tooth;
            tooth.setPointCount(3);
            float tx = x + 4.f + i * 9.f;
            tooth.setPoint(0, sf::Vector2f(tx, y));
            tooth.setPoint(1, sf::Vector2f(tx + 7.f, y));
            tooth.setPoint(2, sf::Vector2f(tx + 3.f, y - 12.f));
            tooth.setFillColor(sf::Color(230, 230, 230));
            window.draw(tooth);
        }
        break;
    }

    case ObstacleType::CROW: {
        // Ailes
        sf::RectangleShape wing(sf::Vector2f(width * 0.85f, 10.f));
        wing.setPosition(x + width * 0.075f, y + 6.f);
        wing.setFillColor(sf::Color(20, 20, 20));
        window.draw(wing);

        // Bec
        sf::ConvexShape beak;
        beak.setPointCount(3);
        beak.setPoint(0, sf::Vector2f(x, y + height / 2.f));
        beak.setPoint(1, sf::Vector2f(x - 14.f, y + height / 2.f));
        beak.setPoint(2, sf::Vector2f(x, y + height / 2.f + 8.f));
        beak.setFillColor(sf::Color(200, 160, 20));
        window.draw(beak);
        break;
    }

    case ObstacleType::DRONE: {
        // 4 helices aux coins
        float hx[4] = { x + 4.f, x + width - 18.f,
                         x + 4.f, x + width - 18.f };
        float hy[4] = { y - 9.f,  y - 9.f,
                         y + height, y + height };
        for (int i = 0; i < 4; i++) {
            sf::RectangleShape rotor(sf::Vector2f(14.f, 6.f));
            rotor.setPosition(hx[i], hy[i]);
            rotor.setFillColor(sf::Color(160, 160, 255));
            window.draw(rotor);
        }

        // Lumiere clignotante (rouge au centre)
        sf::RectangleShape light(sf::Vector2f(8.f, 8.f));
        light.setPosition(x + width / 2.f - 4.f, y + height / 2.f - 4.f);
        light.setFillColor(sf::Color(255, 60, 60));
        window.draw(light);
        break;
    }
    }
}

// ─────────────────────────────────────────
//  Getters
// ─────────────────────────────────────────
sf::FloatRect Obstacle::getHitbox() const {
    return sf::FloatRect(x + 6.f, y + 6.f, width - 12.f, height - 6.f);
}

ObstacleType  Obstacle::getType()     const { return type; }
bool          Obstacle::isOffScreen() const { return x + width < 0.f; }
bool          Obstacle::isActive()    const { return active; }
void          Obstacle::setActive(bool a) { active = a; }