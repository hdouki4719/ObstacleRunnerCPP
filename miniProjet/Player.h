#pragma once

#include <SFML/Graphics.hpp>

enum class PlayerState {
    ALIVE,      // pleine sante
    HURT,       // blesse (1 choc)
    DEAD        // mort (2 chocs)
};

class Player {
public:
    Player();

    void update();
    void handleInput(const sf::Event& event);
    void draw(sf::RenderWindow& window);
    void takeDamage();
    void reset();

    sf::FloatRect   getHitbox()     const;
    bool            getIsAlive()    const;
    int             getLives()      const;
    PlayerState     getState()      const;
    float           getX()          const;
    float           getY()          const;

private:
    float           x, y;           // position
    float           vy;             // vitesse verticale
    float           width, height;  // taille courante
    bool            isJumping;
    bool            isCrouching;
    PlayerState     state;
    int             lives;

    // Invincibilite apres un choc
    float           invincibleTimer;
    bool            isInvincible;

    // Dessin (formes SFML, pas de sprite)
    sf::RectangleShape  body;
    sf::RectangleShape  cape;
    sf::CircleShape     head;
    sf::RectangleShape  legs;

    void applyGravity();
    void updateShapes();
};
