#include "Game.h"
#include "GameState.h"
#include <algorithm>
#include <iostream>

Game::Game()
    : m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 300.f, 4.f, 3.f, 8.f),
      m_gameOver(false),
      m_wygrana(false) {
    reset();
}

void Game::reset() {
    m_paletka = Paletka(320.f, 440.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(320.f, 300.f, 4.f, 3.f, 8.f);
    m_gameOver = false;
    m_wygrana = false;
    m_bloki.clear();

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (BLOCK_WIDTH + 2.f);
            float posY = y * (BLOCK_HEIGHT + 2.f) + 50.f;

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(BLOCK_WIDTH, BLOCK_HEIGHT),
                L
            );
        }
    }
}

void Game::update(sf::Time dt) {
    (void)dt;

    if (m_gameOver) {
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    for (auto& blok : m_bloki) {
        if (m_pilka.collideBrick(blok)) {
            blok.trafienie();
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
                       [](const Stone& blok) { return blok.isDestroyed(); }),
        m_bloki.end()
    );

    if (m_bloki.empty()) {
        std::cout << "WYGRANA!\n";
        m_wygrana = true;
        m_gameOver = true;
    } else if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_wygrana = false;
        m_gameOver = true;
    }
}

void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    m_pilka.draw(target);

    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }
}

bool Game::saveGame(const std::string& filename) const {
    GameState snapshot;
    snapshot.capture(m_paletka, m_pilka, m_bloki);
    return snapshot.saveToFile(filename);
}

bool Game::loadGame(const std::string& filename) {
    GameState snapshot;
    if (!snapshot.loadFromFile(filename)) {
        return false;
    }

    snapshot.apply(m_paletka, m_pilka, m_bloki);
    m_gameOver = false;
    m_wygrana = false;
    return true;
}
