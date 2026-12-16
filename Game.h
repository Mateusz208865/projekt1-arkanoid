#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
public:
    static constexpr float WIDTH = 640.f;
    static constexpr float HEIGHT = 480.f;
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float BLOCK_HEIGHT = 25.f;
    static constexpr float BLOCK_WIDTH = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_gameOver;
    bool m_wygrana;

public:
    Game();
    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool saveGame(const std::string& filename) const;
    bool loadGame(const std::string& filename);

    bool isGameOver() const { return m_gameOver; }
    bool isWin() const { return m_wygrana; }
};
