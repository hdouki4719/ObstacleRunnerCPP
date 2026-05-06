#include "Player.h"
#include "Constants.h"

// ─────────────────────────────────────────
//  Constructeur
// ─────────────────────────────────────────
Player::Player() {
    reset();
}

// ─────────────────────────────────────────
//  Reset — remet le joueur a zero
// ─────────────────────────────────────────
void Player::reset() {
    x               = 150.f;
    y               = GROUND_Y - NORMAL_HEIGHT;
    vy              = 0.f;
    width           = 40.f;
    height          = NORMAL_HEIGHT;
    isJumping       = false;
    isCrouching     = false;
    state           = PlayerState::ALIVE;
    lives           = MAX_LIVES;
    invincibleTimer = 0.f;
    isInvincible    = false;
    updateShapes();
}

// ─────────────────────────────────────────
//  Entrees clavier
// ─────────────────────────────────────────
void Player::handleInput(const sf::Event& event) {
    if (state == PlayerState::DEAD) return;

    if (event.type == sf::Event::KeyPressed) {
        // Saut
        if ((event.key.code == sf::Keyboard::Up ||
             event.key.code == sf::Keyboard::Z) && !isJumping) {
            vy        = JUMP_FORCE;
            isJumping = true;
        }
        // Accroupissement
        if (event.key.code == sf::Keyboard::Down ||
            event.key.code == sf::Keyboard::S) {
            isCrouching = true;
            height      = CROUCH_HEIGHT;
            y           = GROUND_Y - CROUCH_HEIGHT;
        }
    }

    if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::Down ||
            event.key.code == sf::Keyboard::S) {
            isCrouching = false;
            height      = NORMAL_HEIGHT;
        }
    }
}

// ─────────────────────────────────────────
//  Mise a jour
// ─────────────────────────────────────────
void Player::update() {
    if (state == PlayerState::DEAD) return;

    // Gravite
    applyGravity();

    // Timer d'invincibilite apres un choc
    if (isInvincible) {
        invincibleTimer -= 1.f / FPS;
        if (invincibleTimer <= 0.f)
            isInvincible = false;
    }

    updateShapes();
}

// ─────────────────────────────────────────
//  Gravite
// ─────────────────────────────────────────
void Player::applyGravity() {
    if (isCrouching) return;

    vy += GRAVITY;
    y  += vy;

    // Atterrissage sur le sol
    float groundPos = GROUND_Y - height;
    if (y >= groundPos) {
        y         = groundPos;
        vy        = 0.f;
        isJumping = false;
    }
}

// ─────────────────────────────────────────
//  Prendre un degat
// ─────────────────────────────────────────
void Player::takeDamage() {
    if (isInvincible) return;

    lives--;
    isInvincible    = true;
    invincibleTimer = 2.f; // 2 secondes d'invincibilite

    if (lives <= 0) {
        state = PlayerState::DEAD;
    } else {
        state = PlayerState::HURT;
    }
}

// ─────────────────────────────────────────
//  Mise a jour des formes SFML
// ─────────────────────────────────────────
void Player::updateShapes() {
    // Couleur selon etat
    sf::Color bodyColor;
    if (isInvincible && (int)(invincibleTimer * 10) % 2 == 0)
        bodyColor = sf::Color(255, 255, 255, 120); // clignotement
    else if (state == PlayerState::HURT)
        bodyColor = sf::Color(220, 80, 80);
    else
        bodyColor = sf::Color(200, 30, 30); // rouge chaperon

    // Corps
    body.setSize(sf::Vector2f(width - 10.f, height * 0.55f));
    body.setPosition(x + 5.f, y + height * 0.3f);
    body.setFillColor(bodyColor);

    // Cape (triangle derriere)
    cape.setSize(sf::Vector2f(width, height * 0.6f));
    cape.setPosition(x, y + height * 0.25f);
    cape.setFillColor(sf::Color(160, 20, 20));

    // Tete (cercle)
    float headR = 14.f;
    head.setRadius(headR);
    head.setPosition(x + width / 2.f - headR, y);
    head.setFillColor(sf::Color(240, 200, 160));

    // Jambes
    legs.setSize(sf::Vector2f(width - 8.f, height * 0.25f));
    legs.setPosition(x + 4.f, y + height * 0.75f);
    legs.setFillColor(sf::Color(50, 30, 10));
}

// ─────────────────────────────────────────
//  Dessin
// ─────────────────────────────────────────
void Player::draw(sf::RenderWindow& window) {
    window.draw(cape);
    window.draw(body);
    window.draw(legs);
    window.draw(head);

    // Capuche (petit rectangle rouge sur la tete)
    sf::RectangleShape hood(sf::Vector2f(28.f, 12.f));
    hood.setPosition(x + width / 2.f - 14.f, y - 4.f);
    hood.setFillColor(sf::Color(180, 20, 20));
    window.draw(hood);
}

// ─────────────────────────────────────────
//  Getters
// ─────────────────────────────────────────
sf::FloatRect Player::getHitbox() const {
    // Hitbox un peu plus petite que le sprite (plus juste)
    return sf::FloatRect(x + 8.f, y + 10.f, width - 16.f, height - 10.f);
}

bool        Player::getIsAlive() const { return state != PlayerState::DEAD; }
int         Player::getLives()   const { return lives; }
PlayerState Player::getState()   const { return state; }
float       Player::getX()       const { return x; }
float       Player::getY()       const { return y; }
