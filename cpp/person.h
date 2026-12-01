// C++ version of Person.py.
#pragma once

#include <iostream>
#include <string>

class Room;

class Person {
public:
    enum StatusEnum {
        Head = 0,
        Professor = 1,
        Researcher = 2,
        PhD = 3,
    };

    enum SmokingEnum {
        NonSmoker = 0,
        Smoker = 1,
    };

    enum VisitorEnum {
        Few = 0,
        Many = 1,
    };

    std::string Name;
    StatusEnum Status = Head;
    SmokingEnum Smoking = NonSmoker;
    VisitorEnum Visitors = Few;
    Room *StayingIn = nullptr;

    Person(std::string name,
           SmokingEnum smoking,
           VisitorEnum visitors,
           StatusEnum status)
        : Name(name)
        , Status(status)
        , Smoking(smoking)
        , Visitors(visitors) {}

    void Print(std::ostream &out = std::cout) const {
        static const char *statusArray[] = {
            "Head", "Professor", "Researcher", "PhD"};
        static const char *smokingArray[] = {"Non Smoker", "Smoker"};
        static const char *visitorsArray[] = {"Few", "Many"};

        out << "Name: " << Name << "\n";
        out << "Smoking: " << smokingArray[Smoking] << "\n";
        out << "Visitors: " << visitorsArray[Visitors] << "\n";
        out << "Status: " << statusArray[Status] << "\n";
        out << "\n";
    }
};
