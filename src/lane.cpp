#include "lane.h"
#include <iostream>

Lane::Lane(float xPos, float LANE_WIDTH) {

    lane.setPosition(xPos, 0);
    lane.setSize(sf::Vector2f(LANE_WIDTH, 720.f));
    lane.setFillColor(sf::Color(30, 20, 45));

    xPosition = xPos;
}

void Lane::draw(sf::RenderWindow& window)
{
    window.draw(lane);

}

float Lane::getXPos() const {
    return xPosition;
}

float Lane::press(const std::vector<Note>& notes, float songTime) {
    pressed = true;
    lane.setFillColor(sf::Color(88, 75, 107));

    if (notes.empty()) return -1.f;
    if (!notes[0].isActive()) return -1.f;
    float result = abs((notes[0].getHitTime() - songTime));
    if (result < Config::PERFECT_WINDOW) {
        return Config::PERFECT;
    }
    else if (result < Config::GREAT_WINDOW) {
        return Config::GREAT;
    }
    else if (result < Config::GOOD_WINDOW) {
        return Config::GOOD;
    }
    else if (result < Config::HIT_WINDOW) {
        return 0.f;
    }
    return -1.f;
}

void Lane::release() {
    pressed = false;
    lane.setFillColor(sf::Color(30, 20, 45));
}
