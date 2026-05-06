#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "Obstacle.h"

class ObstacleManager {
public:
    ObstacleManager();
    ~ObstacleManager();

    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    void reset();

    // Retourne la liste pour la detection de collision
    std::vector<Obstacle*>& getObstacles();

private:
    std::vector<Obstacle*>  obstacles;
    float                   spawnTimer;      // temps depuis le dernier spawn
    float                   spawnInterval;   // intervalle entre 2 spawns
    float                   currentSpeed;    // vitesse courante des obstacles

    void spawnObstacle();       // cree un obstacle aleatoire
    void removeOffScreen();     // supprime les obstacles sortis a gauche
    void increaseSpeed();       // augmente la difficulte avec le temps
};