#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "note.h"
#include "constants.h"

class Lane {

public:
    Lane(float xPos, float LANE_WIDTH);

    void draw(sf::RenderWindow& window);
    float getXPos() const;
    float press(const std::vector<Note>& notes, float songTime);
    void release();

private:

    sf::RectangleShape lane;
    float xPosition;
    bool pressed;
};