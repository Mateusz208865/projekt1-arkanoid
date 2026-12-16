#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Game.h"
#include "Menu.h"

enum class AppState {
    Menu,
    Playing,
    Scores,
    GameOver,
    Exiting
};

int main() {
    const unsigned int WIDTH = 640;
    const unsigned int HEIGHT = 480;

    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(WIDTH), static_cast<float>(HEIGHT));
    Game game;
    AppState currentState = AppState::Menu;
    sf::Clock deltaClock;
    float toastTimer = 0.f;

    sf::Texture bgTex;
    std::optional<sf::Sprite> bgSprite;
    if (bgTex.loadFromFile("tlo.jpg")) {
        bgSprite.emplace(bgTex);
        sf::Vector2u texSize = bgTex.getSize();
        bgSprite->setScale({
            static_cast<float>(WIDTH) / static_cast<float>(texSize.x),
            static_cast<float>(HEIGHT) / static_cast<float>(texSize.y)
        });
        bgSprite->setColor(sf::Color(160, 160, 160));
    } else {
        std::cerr << "Ostrzezenie: nie udalo sie wczytac pliku tlo.jpg\n";
    }

    sf::RectangleShape overlay({static_cast<float>(WIDTH), static_cast<float>(HEIGHT)});
    overlay.setFillColor(sf::Color(0, 0, 0, 175));

    sf::Texture loseTex;
    sf::Texture winTex;
    sf::Texture endInfoTex;
    sf::Texture scoresTex;
    sf::Texture savedToastTex;
    sf::Texture loadErrorTex;

    Menu::makeTextTexture(loseTex, "PRZEGRANA!", 44, sf::Color::Red);
    Menu::makeTextTexture(winTex, "WYGRANA!", 44, sf::Color::Green);
    Menu::makeTextTexture(endInfoTex, "R / ENTER - Zagraj ponownie\nESC - Powrot do menu", 22, sf::Color::White);
    Menu::makeTextTexture(scoresTex, "Brak zapisanych wynikow\n\nNacisnij ESC, aby wrocic", 24, sf::Color::White);
    Menu::makeTextTexture(savedToastTex, "Gra zapisana! (F5)", 18, sf::Color::Green);
    Menu::makeTextTexture(loadErrorTex, "Brak pliku zapis.txt!", 20, sf::Color::Red);

    sf::Sprite endTitleSprite(loseTex);
    sf::Sprite endInfoSprite(endInfoTex);
    sf::Sprite scoresSprite(scoresTex);
    sf::Sprite toastSprite(savedToastTex);

    endInfoSprite.setOrigin({endInfoTex.getSize().x / 2.f, endInfoTex.getSize().y / 2.f});
    endInfoSprite.setPosition({WIDTH / 2.f, HEIGHT / 2.f + 35.f});

    scoresSprite.setOrigin({scoresTex.getSize().x / 2.f, scoresTex.getSize().y / 2.f});
    scoresSprite.setPosition({WIDTH / 2.f, HEIGHT / 2.f});

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();
        if (toastTimer > 0.f) {
            toastTimer -= dt.asSeconds();
        }

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up ||
                        keyPressed->scancode == sf::Keyboard::Scancode::W) {
                        menu.moveUp();
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::Down ||
                               keyPressed->scancode == sf::Keyboard::Scancode::S) {
                        menu.moveDown();
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        int selected = menu.getSelectedItem();
                        if (selected == 0) {
                            game.reset();
                            toastTimer = 0.f;
                            currentState = AppState::Playing;
                        } else if (selected == 1) {
                            if (game.loadGame("zapis.txt")) {
                                std::cout << "Gra wczytana!\n";
                                toastTimer = 0.f;
                                currentState = AppState::Playing;
                            } else {
                                std::cout << "Blad: nie udalo sie wczytac zapis.txt!\n";
                                toastSprite.setTexture(loadErrorTex, true);
                                toastSprite.setOrigin({loadErrorTex.getSize().x / 2.f, loadErrorTex.getSize().y / 2.f});
                                toastSprite.setPosition({WIDTH / 2.f, HEIGHT - 35.f});
                                toastTimer = 2.0f;
                            }
                        } else if (selected == 2) {
                            currentState = AppState::Scores;
                        } else if (selected == 3) {
                            currentState = AppState::Exiting;
                            window.close();
                        }
                    }
                } else if (currentState == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        toastTimer = 0.f;
                        currentState = AppState::Menu;
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::F5) {
                        if (game.saveGame("zapis.txt")) {
                            std::cout << "Gra zapisana!\n";
                            toastSprite.setTexture(savedToastTex, true);
                            toastSprite.setOrigin({savedToastTex.getSize().x / 2.f, savedToastTex.getSize().y / 2.f});
                            toastSprite.setPosition({WIDTH / 2.f, 20.f});
                            toastTimer = 1.5f;
                        } else {
                            std::cout << "Blad zapisu gry!\n";
                        }
                    }
                } else if (currentState == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        currentState = AppState::Menu;
                    }
                } else if (currentState == AppState::GameOver) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::R ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        game.reset();
                        currentState = AppState::Playing;
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        if (currentState == AppState::Playing) {
            game.update(dt);
            if (game.isGameOver()) {
                currentState = AppState::GameOver;

                const sf::Texture& chosenTex = game.isWin() ? winTex : loseTex;
                endTitleSprite.setTexture(chosenTex, true);
                endTitleSprite.setOrigin({chosenTex.getSize().x / 2.f, chosenTex.getSize().y / 2.f});
                endTitleSprite.setPosition({WIDTH / 2.f, HEIGHT / 2.f - 50.f});
            }
        }

        window.clear(sf::Color(20, 20, 30));

        if (bgSprite) {
            window.draw(*bgSprite);
        }

        if (currentState == AppState::Menu) {
            menu.draw(window);
            if (toastTimer > 0.f) {
                window.draw(toastSprite);
            }
        } else if (currentState == AppState::Playing) {
            game.render(window);
            if (toastTimer > 0.f) {
                window.draw(toastSprite);
            }
        } else if (currentState == AppState::Scores) {
            window.draw(scoresSprite);
        } else if (currentState == AppState::GameOver) {
            game.render(window);
            window.draw(overlay);
            window.draw(endTitleSprite);
            window.draw(endInfoSprite);
        }

        window.display();
    }

    return 0;
}
