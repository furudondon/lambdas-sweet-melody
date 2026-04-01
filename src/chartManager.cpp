#include "chartManager.h"

chartManager::chartManager(std::string gSongName) {
    songName = gSongName;
}

std::vector<Note> chartManager::getNotes(std::vector<Lane>& lanes) {
    std::ifstream beatMap("../charts/" + songName);

    while (getline (beatMap, currLine)) {

        std::stringstream ss(currLine);
        char type;
        ss >> type;

        if (type == 'L') {
            int laneNum;
            float hitTime;
            ss >> laneNum;
            ss >> hitTime;

            notes.push_back(Note(lanes[laneNum].getXPos(), Config::NOTE_SPEED, hitTime, laneNum));
        }

        // if (currLine[0] == 'L') {
        //     std::cout << "found L" << std::endl;
        //     int laneNum = currLine[2] - '0';
        //     std::stringstream ss;
        //     for (int i = 4; i < 9; i++) {
        //         ss << currLine[i];
        //     }
        //     float hitTime = std::stof(ss.str());
        //     float xPos = lanes[laneNum].getXPos();
        //     notes.push_back(Note(xPos, Config::NOTE_SPEED, hitTime, laneNum));
        // }
    }

    beatMap.close();
    return notes;
}

std::vector<konNote> chartManager::getKNotes() {
    std::ifstream beatMap("../charts/" + songName);

    int xPos;
    int yPos;
    float hitTime;

    while (getline(beatMap, currLine)) {

        std::stringstream ss(currLine);
        char type;
        ss >> type;

        if (type == 'K') {
            int x;
            int y;
            float hitTime;
            ss >> x;
            ss >> y;
            ss >> hitTime;

            kNotes.push_back(konNote(x, y, hitTime));
        }

        // if (currLine[0] == 'K') {
        //     std::stringstream x;
        //     std::stringstream y;
        //     std::stringstream hT;

        //     for (int i = 2; i < 5; i++) {
        //         x << currLine[i];
        //     }
        //     xPos = std::stoi(x.str());

        //     for (int i = 6; i < 9; i++) {
        //         y << currLine[i];
        //     }
        //     yPos = std::stoi(y.str());

        //     for (int i = 10; i < 15; i++) {
        //         hT << currLine[i];
        //     }
        //     hitTime = std::stof(hT.str());

        //     kNotes.push_back(konNote(xPos, yPos, hitTime));
        // }
    }

    beatMap.close();
    return kNotes;
}