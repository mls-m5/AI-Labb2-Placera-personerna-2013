// The persons and rooms of Lab2_python.py.
#pragma once

#include "person.h"
#include "room.h"
#include <deque>

struct Lab2Data {
    // deques, so that the pointers stay valid
    std::deque<Person> personList = {
        {"A", Person::NonSmoker, Person::Many, Person::Head},
        {"B", Person::NonSmoker, Person::Many, Person::Professor},
        {"C", Person::NonSmoker, Person::Few, Person::Professor},
        {"D", Person::Smoker, Person::Many, Person::Professor},
        {"E", Person::Smoker, Person::Many, Person::Researcher},
        {"F", Person::NonSmoker, Person::Few, Person::Researcher},
        {"G", Person::NonSmoker, Person::Few, Person::Researcher},
        {"H", Person::NonSmoker, Person::Many, Person::PhD},
        {"I", Person::Smoker, Person::Few, Person::PhD},
        {"J", Person::Smoker, Person::Few, Person::PhD},
        {"K", Person::NonSmoker, Person::Few, Person::PhD},
    };

    std::deque<Room> roomList = {
        {"T10", Room::SuperLarge},
        {"T11", Room::Large},
        {"T12", Room::Large},

        {"T13", Room::Small},
        {"T14", Room::Small},
        {"T15", Room::Small},
        {"T16", Room::Small},

        // Extra som vi lagt till
        {"T17", Room::Large},
        {"T18", Room::SuperLarge},
    };

    std::vector<Person *> persons() {
        std::vector<Person *> ret;
        for (auto &p : personList) {
            ret.push_back(&p);
        }
        return ret;
    }

    std::vector<Room *> rooms() {
        std::vector<Room *> ret;
        for (auto &r : roomList) {
            ret.push_back(&r);
        }
        return ret;
    }
};
