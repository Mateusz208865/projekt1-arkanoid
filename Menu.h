#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Menu {
private:
    int m_selectedItem = 0;
    sf::Texture m_titleTex;
    sf::Sprite m_titleSprite;
    std::vector<sf::Texture> m_optionTextures;
    std::vector<sf::Sprite> m_optionSprites;

public:
    Menu(float width, float height);
    Menu(const Menu&) = delete;
    Menu& operator=(const Menu&) = delete;

    void draw(sf::RenderTarget& target);
    void moveUp();
    void moveDown();
    int getSelectedItem() const { return m_selectedItem; }

    static bool makeTextTexture(sf::Texture& texture, const std::string& text, int fontSize, sf::Color color);
};
