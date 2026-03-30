#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "note.h"
#include "konNote.h"
#include "lane.h"
#include "constants.h"

class chartManager {

public:
    chartManager(std::string songName);
    std::vector<Note> getNotes(std::vector<Lane>& lanes);
    std::vector<konNote> getKNotes();

private:
    std::string songName;
    std::string currLine;
    std::vector<Note> notes;
    std::vector<konNote> kNotes;
    
    
};