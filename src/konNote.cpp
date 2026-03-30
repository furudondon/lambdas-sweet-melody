#include "konNote.h"
#include "constants.h"

konNote::konNote(float xPos, float yPos, float gHitTime) : active(true), apprActive(true) {
    noteRadius = 30.f;
    approachRadius = 60.f;
    x = xPos;
    y = yPos;
    shape.setRadius(noteRadius);
    shape.setFillColor(sf::Color(200, 160, 255));
    shape.setPosition(x - noteRadius, y - noteRadius);

    
    approachShape.setRadius(60.f);
    approachShape.setFillColor(sf::Color::Transparent);
    approachShape.setOutlineColor(sf::Color::White);
    approachShape.setOutlineThickness(2.f);
    approachShape.setPosition(x - approachRadius, y - approachRadius);
    hitTime = gHitTime;
}

void konNote::draw(sf::RenderWindow& window, float songTime) {
    if ((hitTime - songTime) > Config::APPROACH_WINDOW) return;
    if (!active) return;
    window.draw(shape);
    window.draw(approachShape);
}

void konNote::update(float songTime) {
    approachRadius = std::max(noteRadius, noteRadius + (hitTime - songTime) * 20.f);
    if (approachShape.getRadius() == noteRadius) return;
    approachShape.setRadius(approachRadius);
    approachShape.setPosition(x - approachRadius, y - approachRadius);

}

bool konNote::isActive() const {
    return active;
}

float konNote::getX() const {
    return x;
}

float konNote::getY() const {
    return y;
}

float konNote::getHitTime() const {
    return hitTime;
}

void konNote::setActive(bool enabled) {
    active = enabled;
}
