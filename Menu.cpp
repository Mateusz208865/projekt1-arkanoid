#include "Menu.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <cstdint>
#include <cstring>

bool Menu::makeTextTexture(sf::Texture& texture, const std::string& text, int fontSize, sf::Color color) {
    HDC hdc = CreateCompatibleDC(nullptr);
    if (!hdc) return false;

    HFONT hFont = CreateFontA(
        -fontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial"
    );
    if (!hFont) {
        DeleteDC(hdc);
        return false;
    }

    HGDIOBJ oldFont = SelectObject(hdc, hFont);

    RECT calcRect = {0, 0, 0, 0};
    DrawTextA(hdc, text.c_str(), -1, &calcRect, DT_CALCRECT | DT_NOPREFIX);

    int w = (calcRect.right - calcRect.left) + 12;
    int h = (calcRect.bottom - calcRect.top) + 8;
    if (w < 4) w = 4;
    if (h < 4) h = 4;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* dibBits = nullptr;
    HBITMAP hBmp = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &dibBits, nullptr, 0);
    if (!hBmp || !dibBits) {
        SelectObject(hdc, oldFont);
        DeleteObject(hFont);
        DeleteDC(hdc);
        return false;
    }

    HGDIOBJ oldBmp = SelectObject(hdc, hBmp);
    std::memset(dibBits, 0, static_cast<std::size_t>(w * h * 4));

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));

    RECT drawRect = {6, 4, w - 6, h - 4};
    DrawTextA(hdc, text.c_str(), -1, &drawRect, DT_CENTER | DT_NOPREFIX);
    GdiFlush();

    std::vector<std::uint8_t> rgba(static_cast<std::size_t>(w * h * 4));
    const auto* src = static_cast<const std::uint8_t*>(dibBits);

    for (int i = 0; i < w * h; ++i) {
        std::uint8_t alpha = src[i * 4];
        rgba[i * 4 + 0] = color.r;
        rgba[i * 4 + 1] = color.g;
        rgba[i * 4 + 2] = color.b;
        rgba[i * 4 + 3] = alpha;
    }

    SelectObject(hdc, oldBmp);
    DeleteObject(hBmp);
    SelectObject(hdc, oldFont);
    DeleteObject(hFont);
    DeleteDC(hdc);

    if (!texture.resize({static_cast<unsigned int>(w), static_cast<unsigned int>(h)})) {
        return false;
    }
    texture.update(rgba.data());
    return true;
}

Menu::Menu(float width, float height)
    : m_titleSprite(m_titleTex) {
    (void)height;

    makeTextTexture(m_titleTex, "ARKANOID", 48, sf::Color(255, 20, 147));
    m_titleSprite.setTexture(m_titleTex, true);
    sf::Vector2u titleSize = m_titleTex.getSize();
    m_titleSprite.setOrigin({titleSize.x / 2.f, titleSize.y / 2.f});
    m_titleSprite.setPosition({width / 2.f, 70.f});

    const std::vector<std::string> nazwy = {
        "Nowa gra",
        "Wczytaj gre",
        "Wyniki",
        "Wyjscie"
    };

    m_optionTextures.resize(nazwy.size());
    m_optionSprites.reserve(nazwy.size());

    for (std::size_t i = 0; i < nazwy.size(); ++i) {
        makeTextTexture(m_optionTextures[i], nazwy[i], 28, sf::Color::White);
        sf::Sprite sprite(m_optionTextures[i]);
        sprite.setColor(i == 0 ? sf::Color::Yellow : sf::Color::White);

        sf::Vector2u optSize = m_optionTextures[i].getSize();
        sprite.setOrigin({optSize.x / 2.f, optSize.y / 2.f});
        sprite.setPosition({width / 2.f, 175.f + static_cast<float>(i) * 58.f});

        m_optionSprites.push_back(sprite);
    }
}

void Menu::draw(sf::RenderTarget& target) {
    target.draw(m_titleSprite);
    for (const auto& sprite : m_optionSprites) {
        target.draw(sprite);
    }
}

void Menu::moveUp() {
    if (m_optionSprites.empty()) return;

    m_optionSprites[m_selectedItem].setColor(sf::Color::White);
    m_selectedItem = (m_selectedItem - 1 + static_cast<int>(m_optionSprites.size())) % static_cast<int>(m_optionSprites.size());
    m_optionSprites[m_selectedItem].setColor(sf::Color::Yellow);
}

void Menu::moveDown() {
    if (m_optionSprites.empty()) return;

    m_optionSprites[m_selectedItem].setColor(sf::Color::White);
    m_selectedItem = (m_selectedItem + 1) % static_cast<int>(m_optionSprites.size());
    m_optionSprites[m_selectedItem].setColor(sf::Color::Yellow);
}
