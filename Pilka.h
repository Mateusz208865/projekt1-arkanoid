#pragma once
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include "Paletka.h"
#include "Stone.h"

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float sx, float sy, float svx, float svy, float sradius)
        : x(sx), y(sy), vx(svx), vy(svy), radius(sradius) {
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void reset(sf::Vector2f pos, sf::Vector2f vel) {
        x = pos.x;
        y = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition({x, y});
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() {
        vx = -vx;
    }

    void bounceY() {
        vy = -vy;
    }

    void collideWalls(float width, float height) {
        (void)height;

        if (x - radius <= 0.f) {
            x = radius;
            bounceX();
            shape.setPosition({x, y});
        } else if (x + radius >= width) {
            x = width - radius;
            bounceX();
            shape.setPosition({x, y});
        }

        if (y - radius <= 0.f) {
            y = radius;
            bounceY();
            shape.setPosition({x, y});
        }
    }

    bool collidePaddle(const Paletka& p) {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();

        bool overHorizontally = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
        bool touchingFromTop = ((y + radius) >= (palY - palH / 2.f)) && ((y - radius) < (palY - palH / 2.f));

        if (overHorizontally && touchingFromTop) {
            vy = -std::abs(vy);
            y = (palY - palH / 2.f) - radius;
            shape.setPosition({x, y});
            return true;
        }

        return false;
    }

    bool collideBrick(const Stone& blok) {
        if (blok.isDestroyed()) {
            return false;
        }

        sf::FloatRect bounds = blok.getGlobalBounds();
        float left = bounds.position.x;
        float right = bounds.position.x + bounds.size.x;
        float top = bounds.position.y;
        float bottom = bounds.position.y + bounds.size.y;

        if (x + radius <= left || x - radius >= right ||
            y + radius <= top || y - radius >= bottom) {
            return false;
        }

        float overlapLeft = (x + radius) - left;
        float overlapRight = right - (x - radius);
        float overlapTop = (y + radius) - top;
        float overlapBottom = bottom - (y - radius);

        float minOverlapX = std::min(overlapLeft, overlapRight);
        float minOverlapY = std::min(overlapTop, overlapBottom);

        if (minOverlapX < minOverlapY) {
            if (overlapLeft < overlapRight) {
                x = left - radius;
            } else {
                x = right + radius;
            }
            bounceX();
        } else {
            if (overlapTop < overlapBottom) {
                y = top - radius;
            } else {
                y = bottom + radius;
            }
            bounceY();
        }

        shape.setPosition({x, y});
        return true;
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};
