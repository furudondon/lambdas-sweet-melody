#include "note.h"

Note::Note(float xPos, float speed, float gHitTime, int gLaneNum) : speed(speed), active(true)
{
    shape.setSize(sf::Vector2f(60.f, 20.f));
    shape.setFillColor(sf::Color(200, 160, 255));
    shape.setPosition(xPos, -20.f);
    hitTime = gHitTime;
    xPosition = xPos;
    laneNum = gLaneNum;
}

void Note::update(float songTime) {
    shape.setPosition(xPosition, 620 - (hitTime - songTime) * speed);
    if (shape.getPosition().y > 720.f)
        active = false;
}

void Note::draw(sf::RenderWindow& window) {
    if (active)
        window.draw(shape);
}

bool Note::isActive() const {
    return active;
}

float Note::getHitTime() const {
    return hitTime;
}

void Note::setActive(bool enabled) {
    active = enabled;
}

int Note::getLaneNum() const {
    return laneNum;
}