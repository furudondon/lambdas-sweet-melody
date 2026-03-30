#pragma once
#include <SFML/Graphics.hpp>

class Note {

public:
    Note(float xPos, float speed, float gHitTime, int gLaneNum);

    void update(float dt);
    void draw(sf::RenderWindow& window);
    bool isActive() const;
    void setActive(bool enabled);
    float getHitTime() const;
    int getLaneNum() const;

private:
    sf::RectangleShape shape;
    float speed;
    bool active;
    float hitTime;
    float xPosition;
    int laneNum;
};