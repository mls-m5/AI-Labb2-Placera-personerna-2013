// C++ version of Room.py.
#pragma once

#include "person.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

inline const char *roomSizeName(int roomSize) {
    switch (roomSize) {
    case 1:
        return "Small";
    case 2:
        return "Large";
    default:
        return "Super Large";
    }
}

class Room {
public:
    enum RoomEnum {
        Small = 1,
        Large = 2,
        SuperLarge = 3,
    };

    std::string Name;
    RoomEnum RoomSize = Small;
    int FreeSpaces = 0;
    std::vector<Person *> Inhabitants;
    int TotalConstraints = 0;

    Room(std::string name, RoomEnum roomSize)
        : Name(name)
        , RoomSize(roomSize)
        , FreeSpaces(roomSize) {}

    bool Assign(Person *person) {
        if (FreeSpaces <= 0 || person->StayingIn) {
            return false;
        }
        Inhabitants.push_back(person);
        FreeSpaces -= 1;
        person->StayingIn = this;
        return true;
    }

    void Remove(Person *person) {
        person->StayingIn = nullptr;
        Inhabitants.erase(
            std::find(Inhabitants.begin(), Inhabitants.end(), person));
        FreeSpaces += 1;
    }

    void Print(std::ostream &out = std::cout) const {
        out << "Name: " << Name << "\n";
        out << "RoomSize: " << roomSizeName(RoomSize) << "\n";
        out << "FreeSpaces: " << FreeSpaces << "\n";
        out << "Inhabitants:\n";
        for (auto inhabitant : Inhabitants) {
            inhabitant->Print(out);
        }
    }
};
