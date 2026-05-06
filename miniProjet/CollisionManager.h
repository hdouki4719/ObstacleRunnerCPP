#pragma once

#include "Player.h"
#include "ObstacleManager.h"

class CollisionManager {
public:
    // Verifie toutes les collisions joueur/obstacles
    // Appelle player.takeDamage() si collision detectee
    static void handleCollisions(Player& player, ObstacleManager& obsManager);

private:
    // Verifie si deux rectangles se chevauchent
    static bool rectsOverlap(const sf::FloatRect& a, const sf::FloatRect& b);
};