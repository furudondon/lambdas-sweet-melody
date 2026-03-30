#pragma once
#include "note.h"
#include "math.h"

class konNote {

public:
    konNote(float xPos, float yPos, float gHitTime);
    void draw(sf::RenderWindow& window, float songTime);
    void update(float songTime);
    bool isActive() const;
    float getX() const;
    float getY() const;
    float getHitTime() const;
    void setActive(bool enabled);
private:
    sf::CircleShape shape;
    sf::CircleShape approachShape;
    float x;
    float y;
    float hitTime;
    float noteRadius;
    float approachRadius;
    bool active;
    bool apprActive;
};