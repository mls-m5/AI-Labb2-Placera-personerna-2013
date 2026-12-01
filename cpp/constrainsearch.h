// C++ version of ConstrainSearch.py: places the persons in the rooms with a
// backtracking search under the constraints of the lab.
#pragma once

#include "person.h"
#include "room.h"
#include <optional>
#include <vector>

using Persons = std::vector<Person *>;
using Rooms = std::vector<Room *>;

bool CanAssign(Room &room, Person &p);

bool HighStatus(Room &room, Person &person);
bool Smoker(Room &room, Person &person);
bool LiveAlone(Room &room, Person &person);
bool ManyVisitors(Room &room, Person &person);
bool FullRoom(Room &room, Person &person);

class ConstrainSearch {
public:
    Persons persons;
    Rooms rooms;
    int NoOfCalls = 0;
    bool Optimization = true;

    ConstrainSearch(Persons persons, Rooms rooms)
        : persons(persons)
        , rooms(rooms) {}

    // The rooms with the persons placed in them, or nothing if there is no
    // way to place them.
    std::optional<Rooms> Start(bool optimization);

private:
    std::optional<Rooms> Assign(Persons persons, Rooms rooms);
};
