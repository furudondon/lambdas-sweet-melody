#include "audioManager.h"

AudioManager::AudioManager() {
    
}

void AudioManager::play(std::string audioFile) {
    music.openFromFile(audioFile);
    music.play();
}

float AudioManager::getSongTime() {
    return music.getPlayingOffset().asSeconds();
}