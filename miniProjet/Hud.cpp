#include "HUD.h"
#include "Constants.h"
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>

const float HUD::BAR_W = 180.f;
const float HUD::BAR_H = 16.f;

// ─────────────────────────────────────────
//  Constructeur
// ─────────────────────────────────────────
HUD::HUD()
    : font(nullptr), fontReady(false),
    currentTime(GAME_DURATION),
    currentLives(MAX_LIVES),
    currentProgress(0.f)
{
    // ── Barre chrono (haut droite) ──
    timerBg.setSize(sf::Vector2f(BAR_W, BAR_H));
    timerBg.setPosition(WINDOW_WIDTH - BAR_W - 20.f, 16.f);
    timerBg.setFillColor(sf::Color(20, 20, 60));
    timerBg.setOutlineColor(sf::Color(60, 80, 180));
    timerBg.setOutlineThickness(1.f);

    timerFill.setSize(sf::Vector2f(BAR_W, BAR_H));
    timerFill.setPosition(WINDOW_WIDTH - BAR_W - 20.f, 16.f);
    timerFill.setFillColor(sf::Color(80, 140, 255));

    // ── Barre vies (haut gauche) ──
    lifeBg.setSize(sf::Vector2f(BAR_W, BAR_H));
    lifeBg.setPosition(20.f, 16.f);
    lifeBg.setFillColor(sf::Color(50, 10, 10));
    lifeBg.setOutlineColor(sf::Color(160, 40, 40));
    lifeBg.setOutlineThickness(1.f);

    lifeFill.setSize(sf::Vector2f(BAR_W, BAR_H));
    lifeFill.setPosition(20.f, 16.f);
    lifeFill.setFillColor(sf::Color(210, 50, 50));

    // ── Barre progression (haut centre) ──
    progBg.setSize(sf::Vector2f(BAR_W, BAR_H));
    progBg.setPosition((WINDOW_WIDTH - BAR_W) / 2.f, 16.f);
    progBg.setFillColor(sf::Color(15, 40, 10));
    progBg.setOutlineColor(sf::Color(60, 140, 30));
    progBg.setOutlineThickness(1.f);

    progFill.setSize(sf::Vector2f(0.f, BAR_H));
    progFill.setPosition((WINDOW_WIDTH - BAR_W) / 2.f, 16.f);
    progFill.setFillColor(sf::Color(90, 200, 50));

    // ── Coeurs ──
    for (int i = 0; i < MAX_LIVES; i++) {
        hearts[i].setRadius(7.f);
        hearts[i].setPosition(20.f + i * 20.f, 38.f);
        hearts[i].setFillColor(sf::Color(210, 50, 50));
    }
}

// ─────────────────────────────────────────
//  Recevoir la police
// ─────────────────────────────────────────
void HUD::setFont(sf::Font& f) {
    font = &f;
    fontReady = true;
}

// ─────────────────────────────────────────
//  Mise a jour
// ─────────────────────────────────────────
void HUD::update(float timeRemaining, int lives, float progress) {
    currentTime = timeRemaining;
    currentLives = lives;
    currentProgress = progress;

    // Chrono
    float tr = timeRemaining / GAME_DURATION;
    if (tr < 0.f) tr = 0.f;
    timerFill.setSize(sf::Vector2f(BAR_W * tr, BAR_H));
    if (tr < 0.25f) timerFill.setFillColor(sf::Color(255, 50, 50));
    else if (tr < 0.5f)  timerFill.setFillColor(sf::Color(255, 180, 40));
    else                 timerFill.setFillColor(sf::Color(80, 140, 255));

    // Vies
    float lr = (float)lives / (float)MAX_LIVES;
    lifeFill.setSize(sf::Vector2f(BAR_W * lr, BAR_H));
    lifeFill.setFillColor(lives == MAX_LIVES
        ? sf::Color(210, 50, 50)
        : sf::Color(220, 120, 20));

    // Progression
    float pr = progress;
    if (pr > 1.f) pr = 1.f;
    progFill.setSize(sf::Vector2f(BAR_W * pr, BAR_H));

    // Coeurs
    for (int i = 0; i < MAX_LIVES; i++)
        hearts[i].setFillColor(i < lives
            ? sf::Color(210, 50, 50)
            : sf::Color(60, 20, 20));
}

// ─────────────────────────────────────────
//  Dessin
// ─────────────────────────────────────────
void HUD::draw(sf::RenderWindow& window) {
    // Fond HUD
    sf::RectangleShape bg(sf::Vector2f(WINDOW_WIDTH, 62.f));
    bg.setFillColor(sf::Color(0, 0, 0, 150));
    window.draw(bg);

    // Barres
    window.draw(lifeBg);    window.draw(lifeFill);
    window.draw(progBg);    window.draw(progFill);
    window.draw(timerBg);   window.draw(timerFill);

    // Coeurs
    for (int i = 0; i < MAX_LIVES; i++)
        window.draw(hearts[i]);

    if (!fontReady) return;

    // ── Labels des barres ──
    drawLabel(window, "Vies", 20.f, 38.f, 13, sf::Color(200, 100, 100));
    drawLabel(window, "Distance", (WINDOW_WIDTH - BAR_W) / 2.f, 38.f, 13, sf::Color(120, 200, 70));
    drawLabel(window, "Temps", WINDOW_WIDTH - BAR_W - 20.f, 38.f, 13, sf::Color(100, 140, 240));

    // ── Chrono en chiffres ──
    int secs = (int)std::ceil(currentTime);
    if (secs < 0) secs = 0;

    std::ostringstream ss;
    ss << std::setw(2) << std::setfill('0') << secs << "s";

    sf::Text timerText;
    timerText.setFont(*font);
    timerText.setString(ss.str());
    timerText.setCharacterSize(14);
    timerText.setFillColor(sf::Color(220, 220, 255));
    timerText.setPosition(WINDOW_WIDTH - 20.f - 30.f, 16.f);
    window.draw(timerText);

    // ── Pourcentage progression ──
    int pct = (int)(currentProgress * 100.f);
    if (pct > 100) pct = 100;

    sf::Text progText;
    progText.setFont(*font);
    progText.setString(std::to_string(pct) + "%");
    progText.setCharacterSize(13);
    progText.setFillColor(sf::Color(180, 240, 140));
    progText.setPosition((WINDOW_WIDTH - BAR_W) / 2.f + BAR_W + 4.f, 16.f);
    window.draw(progText);
}

// ─────────────────────────────────────────
//  Utilitaire label
// ─────────────────────────────────────────
void HUD::drawLabel(sf::RenderWindow& w, const std::string& str,
    float x, float y, unsigned int size, sf::Color color) {
    if (!fontReady) return;
    sf::Text t;
    t.setFont(*font);
    t.setString(str);
    t.setCharacterSize(size);
    t.setFillColor(color);
    t.setPosition(x, y);
    w.draw(t);
}