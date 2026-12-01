#include "constrainsearch.h"
#include <stdexcept>

namespace {

Person *Pop(Persons &persons) {
    if (persons.empty()) {
        return nullptr;
    }
    auto person = persons.front();
    persons.erase(persons.begin());
    return person;
}

Person *PopPopMostConststrained(Persons &persons, Rooms &rooms) {
    int largestNoOfConstraints = 0;
    Person *mostConstrainedPerson = nullptr;
    for (auto p : persons) {
        int personalConstraints = 0;
        for (auto r : rooms) {
            if (!CanAssign(*r, *p)) {
                personalConstraints += 1;
            }
        }
        if (personalConstraints > largestNoOfConstraints) {
            mostConstrainedPerson = p;
            largestNoOfConstraints = personalConstraints;
        }
    }
    if (!persons.empty()) {
        // Python's persons.remove(None) stopped the program with a
        // ValueError when nobody had any constraint.
        auto it = std::find(persons.begin(), persons.end(), mostConstrainedPerson);
        if (it == persons.end()) {
            throw std::runtime_error("no person is constrained");
        }
        persons.erase(it);
        return mostConstrainedPerson;
    }
    return nullptr;
}

Rooms SortForLeastConstrainedRoom(Rooms rooms,
                                  Persons &persons,
                                  Person *selectedPerson) {
    for (auto room : rooms) {
        if (CanAssign(*room, *selectedPerson)) {
            room->Assign(selectedPerson);
            room->TotalConstraints = 0;
            for (auto p : persons) {
                for (auto innerRoom : rooms) {
                    if (!CanAssign(*innerRoom, *p)) {
                        room->TotalConstraints += 1;
                    }
                }
            }
            room->Remove(selectedPerson);
        }
    }
    // sorted() in Python is stable
    std::stable_sort(rooms.begin(), rooms.end(), [](Room *a, Room *b) {
        return a->TotalConstraints < b->TotalConstraints;
    });
    return rooms;
}

bool TryPlace(Room &room, Person &p) {
    if (!CanAssign(room, p)) {
        return false;
    }
    room.Assign(&p);
    return true;
}

bool isHighStatus(const Person &person) {
    return person.Status == Person::Head || person.Status == Person::Professor;
}

} // namespace

bool CanAssign(Room &room, Person &p) {
    // flist = [HighStatus, Smoker, FullRoom, ManyVisitors, LiveAlone]
    return HighStatus(room, p) && Smoker(room, p) && FullRoom(room, p) &&
           ManyVisitors(room, p) && LiveAlone(room, p);
}

bool HighStatus(Room &room, Person &person) {
    if (isHighStatus(person)) {
        if (room.RoomSize == Room::Small) {
            return false;
        }
    }
    return true;
}

bool Smoker(Room &room, Person &person) {
    for (auto p : room.Inhabitants) {
        if (p->Smoking != person.Smoking) {
            return false;
        }
    }
    return true;
}

bool LiveAlone(Room &room, Person &person) {
    if (isHighStatus(person)) {
        if (!room.Inhabitants.empty()) {
            return false;
        }
    }
    else {
        for (auto p : room.Inhabitants) {
            if (isHighStatus(*p)) {
                return false;
            }
        }
    }
    return true;
}

bool ManyVisitors(Room &room, Person &person) {
    if (person.Visitors == Person::Few) {
        return true;
    }
    for (auto p : room.Inhabitants) {
        if (p->Visitors == Person::Many) {
            return false;
        }
    }
    return true;
}

bool FullRoom(Room &room, Person &) {
    if (room.FreeSpaces <= 0) {
        return false;
    }
    return true;
}

std::optional<Rooms> ConstrainSearch::Start(bool optimization) {
    NoOfCalls = 0;
    Optimization = optimization;
    return Assign(persons, rooms);
}

std::optional<Rooms> ConstrainSearch::Assign(Persons persons, Rooms rooms) {
    NoOfCalls += 1;
    Person *current = nullptr;
    if (Optimization) {
        current = PopPopMostConststrained(persons, rooms);
    }
    else {
        current = Pop(persons);
    }
    if (!current) {
        return rooms;
    }
    if (Optimization) {
        rooms = SortForLeastConstrainedRoom(rooms, persons, current);
    }
    for (auto room : rooms) {
        if (TryPlace(*room, *current)) {
            auto result = Assign(persons, rooms);
            if (result) {
                return result;
            }
            room->Remove(current);
        }
    }
    return std::nullopt;
}
