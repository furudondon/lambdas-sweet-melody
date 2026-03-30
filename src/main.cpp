#include <SFML/Graphics.hpp>
#include "note.h"
#include "lane.h"
#include "audioManager.h"
#include <vector>
#include <SFML/Audio.hpp>
#include "constants.h"
#include <iostream>
#include "konNote.h"
#include <math.h>
#include "chartManager.h"

const int LANE_COUNT = 4;
const float LANE_WIDTH = 60.f;
const float LANE_GAP = 16.f;
const float LANE_START_X = 208.f;

void deleteNote(Note& note, std::vector<Note>& notes) {
    note.setActive(false);
    notes.erase(notes.begin());
}

void deleteKNote(int index, std::vector<konNote>& notes){
    notes[index].setActive(false);
    notes.erase(notes.begin() + index);
}

void checkTiming(float result, std::vector<Note>& laneNotes)
{
    if (result == Config::PERFECT)
    {
        std::cout << "perfect" << std::endl;
    }
    else if (result == Config::GREAT)
    {
        std::cout << "great" << std::endl;
    }
    else if (result == Config::GOOD)
    {
        std::cout << "good" << std::endl;
    }
    else if (result == 0)
    {
        std::cout << "miss" << std::endl;
    }

    deleteNote(laneNotes[0], laneNotes);
}



int main()
{

    sf::RenderWindow window(
        sf::VideoMode(720, 720),
        "Lambda's Sweet Melody");
    window.setFramerateLimit(60);

    std::vector<Lane> lanes;
    lanes.reserve(LANE_COUNT);
    sf::RectangleShape hitLine(sf::Vector2f(288.f, 4.f));
    hitLine.setFillColor(sf::Color(255, 215, 0));
    hitLine.setPosition(LANE_START_X, 620.f);

    std::vector<Note> laneNotes[4];
    std::vector<konNote> kNotes;

    AudioManager audioManager;
    chartManager chartManager("victima_propiciatoria.ldbm");

    for (int i = 0; i < LANE_COUNT; i++)
    {
        lanes.emplace_back(LANE_START_X + i * (LANE_WIDTH + LANE_GAP), LANE_WIDTH);
    }

    std::vector<Note> bmNotes = chartManager.getNotes(lanes);

    for (int i = 0; i < bmNotes.size(); i++) {
        int laneNum = bmNotes[i].getLaneNum();
        laneNotes[laneNum].push_back(bmNotes[i]);
    }
    bmNotes.erase(bmNotes.begin(), bmNotes.end());

    std::vector<konNote> bmKNotes = chartManager.getKNotes();

    for (int i = 0; i < bmKNotes.size(); i++) {
        kNotes.push_back(bmKNotes[i]);
    }
    bmKNotes.erase(bmKNotes.begin(), bmKNotes.end());

    //laneNotes[0].push_back(Note(lanes[0].getXPos(), 400.f, 1.f, 0));

    //kNotes.push_back(konNote(400.f, 400.f, 3.f));

    sf::Clock clock;
    audioManager.play("../audio/Victima_Propiciatoria.wav");

    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Escape)
                    window.close();

                if (event.key.code == sf::Keyboard::A)
                {
                    float result = lanes[0].press(laneNotes[0], audioManager.getSongTime());
                    if (result == -1.f) continue;
                    checkTiming(result, laneNotes[0]);
                }
                if (event.key.code == sf::Keyboard::S)
                {
                    float result = lanes[1].press(laneNotes[1], audioManager.getSongTime());
                    if (result == -1.f) continue;
                    checkTiming(result, laneNotes[1]);
                }
                if (event.key.code == sf::Keyboard::D)
                {
                    float result = lanes[2].press(laneNotes[2], audioManager.getSongTime());
                    if (result == -1.f) continue;
                    checkTiming(result, laneNotes[2]);
                }
                if (event.key.code == sf::Keyboard::F)
                {
                    float result = lanes[3].press(laneNotes[3], audioManager.getSongTime());
                    if (result == -1.f) continue;
                    checkTiming(result, laneNotes[3]);
                }
            }

            if (event.type == sf::Event::KeyReleased)
            {
                if (event.key.code == sf::Keyboard::A)
                    lanes[0].release();
                if (event.key.code == sf::Keyboard::S)
                    lanes[1].release();
                if (event.key.code == sf::Keyboard::D)
                    lanes[2].release();
                if (event.key.code == sf::Keyboard::F)
                    lanes[3].release();
            }
        
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    for (int i = 0; i < kNotes.size(); i++) {
                        if (!kNotes[i].isActive()) continue;
                        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                        float dist = sqrt(pow((kNotes[i].getX() - mousePos.x), 2) + pow((kNotes[i].getY() - mousePos.y), 2));
                        if (dist < Config::CLICK_DIST) {
                            std::cout << "clicked" << std::endl;
                            float result = abs(kNotes[i].getHitTime() - audioManager.getSongTime());
                            if (result < Config::PERFECT_WINDOW) {
                                std::cout << "perfect" << std::endl;
                                deleteKNote(i, kNotes);
                            }
                            else if (result < Config::GREAT_WINDOW) {
                                std::cout << "great" << std::endl;
                                deleteKNote(i, kNotes);
                            }
                            else if (result < Config::GOOD_WINDOW) {
                                std::cout << "good" << std::endl;
                                deleteKNote(i, kNotes);
                            }
                            else if (result < Config::HIT_WINDOW) {
                                std::cout << "miss" << std::endl;
                                deleteKNote(i, kNotes);
                            }
                            
                        }
                    }
                }
            }
        }

        float dt = clock.restart().asSeconds();

        window.clear(sf::Color(15, 10, 25));

        for (int i = 0; i < LANE_COUNT; i++)
        {
            lanes[i].draw(window);
        }

        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < laneNotes[i].size(); j++)
            {
                if (laneNotes[i].empty()) continue;

                if ((laneNotes[i][j].getHitTime() - audioManager.getSongTime()) < -Config::HIT_WINDOW)
                {
                    std::cout << "miss" << std::endl;
                    deleteNote(laneNotes[i][j], laneNotes[i]);
                    continue;
                }
                laneNotes[i][j].update(audioManager.getSongTime());
                laneNotes[i][j].draw(window);
            }
        }

        for (int i = 0; i < kNotes.size(); i++) {

            if (kNotes.empty()) continue;

            if ((kNotes[i].getHitTime() - audioManager.getSongTime()) < -Config::HIT_WINDOW) {
                std::cout << "miss" << std::endl;
                deleteKNote(i, kNotes);
                continue;
            }
            kNotes[i].update(audioManager.getSongTime());
            kNotes[i].draw(window, audioManager.getSongTime());
        }

        
        window.draw(hitLine);

        window.display();
    }

    return 0;
}


