#pragma once

#include <SFML/Graphics.hpp>

// Type d'obstacle
enum class ObstacleType {
    WOLF,   // au sol  -> le joueur doit SAUTER
    TRAP,   // au sol  -> le joueur doit SAUTER
    CROW,   // en l'air -> le joueur doit SE BAISSER
    DRONE   // en l'air -> le joueur doit SE BAISSER
};

class Obstacle {
public:
    Obstacle(ObstacleType type, float speed);

    void update();
    void draw(sf::RenderWindow& window);

    sf::FloatRect   getHitbox()     const;
    ObstacleType    getType()       const;
    bool            isOffScreen()   const;
    bool            isActive()      const;
    void            setActive(bool active);

private:
    float           x, y;
    float           width, height;
    float           speed;
    ObstacleType    type;
    bool            active;

    sf::RectangleShape  shape;      // forme principale
    sf::RectangleShape  detail;     // detail decoratif

    void initByType();              // positionne Y et couleur selon le type
};

