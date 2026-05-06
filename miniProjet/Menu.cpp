#include "Menu.h"
#include "Constants.h"

// ─────────────────────────────────────────
//  Constructeur
// ─────────────────────────────────────────
Menu::Menu()
    : font(nullptr), fontReady(false),
    selectedIndex(0),
    colorNormal(sf::Color(160, 210, 100)),
    colorSelected(sf::Color(255, 240, 80))
{
    background.setSize(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    background.setFillColor(sf::Color(10, 25, 5));

    titleBar.setSize(sf::Vector2f(WINDOW_WIDTH, 8.f));
    titleBar.setPosition(0.f, 0.f);
    titleBar.setFillColor(sf::Color(100, 180, 50));

    selector.setFillColor(sf::Color(50, 100, 30, 130));
    selector.setOutlineColor(sf::Color(200, 255, 100));
    selector.setOutlineThickness(2.f);
}

// ─────────────────────────────────────────
//  Recevoir la police depuis Game
// ─────────────────────────────────────────
void Menu::setFont(sf::Font& f) {
    font = &f;
    fontReady = true;
    buildTexts();
}

// ─────────────────────────────────────────
//  Construction des textes
// ─────────────────────────────────────────
void Menu::buildTexts() {
    if (!fontReady) return;

    // Titre
    title.setFont(*font);
    title.setString("Le Petit Chaperon Rouge");
    title.setCharacterSize(50);
    title.setFillColor(sf::Color(200, 240, 100));
    title.setStyle(sf::Text::Bold);
    centerText(title, 110.f);

    // Sous-titre
    subtitle.setFont(*font);
    subtitle.setString("~ Course vers grand-mere ~");
    subtitle.setCharacterSize(20);
    subtitle.setFillColor(sf::Color(100, 160, 60));
    centerText(subtitle, 178.f);

    // 3 options
    std::vector<std::string> labels = { "Jouer", "A propos", "Quitter" };
    options.clear();

    for (int i = 0; i < (int)labels.size(); i++) {
        sf::Text opt;
        //opt.setFont(*font);
        opt.setString(labels[i]);
        opt.setCharacterSize(32);
        opt.setFillColor(i == 0 ? colorSelected : colorNormal);
        centerText(opt, 290.f + i * 90.f);
        options.push_back(opt);
    }
}

// ─────────────────────────────────────────
//  Gestion clavier
// ─────────────────────────────────────────
void Menu::handleInput(const sf::Event& event) {
    if (!fontReady || event.type != sf::Event::KeyPressed) return;

    for (auto& opt : options)
        opt.setFillColor(colorNormal);

    if (event.key.code == sf::Keyboard::Up ||
        event.key.code == sf::Keyboard::Z) {
        selectedIndex--;
        if (selectedIndex < 0)
            selectedIndex = (int)options.size() - 1;
    }
    else if (event.key.code == sf::Keyboard::Down ||
        event.key.code == sf::Keyboard::S) {
        selectedIndex++;
        if (selectedIndex >= (int)options.size())
            selectedIndex = 0;
    }

    options[selectedIndex].setFillColor(colorSelected);
}

// ─────────────────────────────────────────
//  Dessin
// ─────────────────────────────────────────
void Menu::draw(sf::RenderWindow& window) {
    window.draw(background);
    window.draw(titleBar);

    // Ligne decorative
    sf::RectangleShape line(sf::Vector2f(400.f, 1.f));
    line.setPosition((WINDOW_WIDTH - 400.f) / 2.f, 215.f);
    line.setFillColor(sf::Color(70, 130, 35));
    window.draw(line);

    if (!fontReady) {
        // Fallback sans police : rectangles
        for (int i = 0; i < 3; i++) {
            sf::RectangleShape btn(sf::Vector2f(340.f, 55.f));
            btn.setPosition((WINDOW_WIDTH - 340.f) / 2.f, 275.f + i * 90.f);
            btn.setFillColor(i == selectedIndex
                ? sf::Color(100, 180, 50, 200)
                : sf::Color(40, 80, 20, 150));
            btn.setOutlineColor(sf::Color(120, 200, 70));
            btn.setOutlineThickness(1.5f);
            window.draw(btn);
        }
        return;
    }

    window.draw(title);
    window.draw(subtitle);

    // Rectangle de selection
    if (!options.empty()) {
        sf::FloatRect b = options[selectedIndex].getGlobalBounds();
        selector.setPosition(b.left - 24.f, b.top - 10.f);
        selector.setSize(sf::Vector2f(b.width + 48.f, b.height + 20.f));
        window.draw(selector);

        // Triangle indicateur
        sf::ConvexShape arrow;
        arrow.setPointCount(3);
        float ay = b.top + b.height / 2.f;
        float ax = b.left - 30.f;
        arrow.setPoint(0, sf::Vector2f(ax, ay - 10.f));
        arrow.setPoint(1, sf::Vector2f(ax, ay + 10.f));
        arrow.setPoint(2, sf::Vector2f(ax + 16.f, ay));
        arrow.setFillColor(sf::Color(200, 255, 100));
        window.draw(arrow);
    }

    for (auto& opt : options)
        window.draw(opt);

    // Instruction en bas
    sf::Text hint;
    hint.setFont(*font);
    hint.setString("[Haut / Bas] Naviguer     [Entree] Valider     [Echap] Quitter");
    hint.setCharacterSize(15);
    hint.setFillColor(sf::Color(70, 120, 40));
    sf::FloatRect hb = hint.getLocalBounds();
    hint.setPosition((WINDOW_WIDTH - hb.width) / 2.f, WINDOW_HEIGHT - 45.f);
    window.draw(hint);
}

// ─────────────────────────────────────────
//  Getters / Reset
// ─────────────────────────────────────────
int Menu::getSelectedOption() const { return selectedIndex; }

void Menu::reset() {
    selectedIndex = 0;
    if (!fontReady) return;
    for (auto& opt : options)
        opt.setFillColor(colorNormal);
    if (!options.empty())
        options[0].setFillColor(colorSelected);
}

// ─────────────────────────────────────────
//  Centrer un texte horizontalement
// ─────────────────────────────────────────
void Menu::centerText(sf::Text& text, float y) {
    sf::FloatRect b = text.getLocalBounds();
    text.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    text.setPosition(WINDOW_WIDTH / 2.f, y);
}