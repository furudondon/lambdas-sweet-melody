#pragma once
#include <SFML/Audio.hpp>
#include <string>

class AudioManager {

public:
    AudioManager();
    float getSongTime();
    void play(std::string audioFile);
    void stop();

private:
    sf::Music music;
};