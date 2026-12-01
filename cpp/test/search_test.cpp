// The C++ search gives the same placement and number of calls as the
// Python program (ConstrainSearch.py with the data of Lab2_python.py).

#include "../constrainsearch.h"
#include "../lab2data.h"
#include <iostream>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string &what) {
    if (!condition) {
        std::cout << "failed: " << what << std::endl;
        ++failures;
    }
}

std::string describe(const Rooms &rooms) {
    std::string text;
    for (auto room : rooms) {
        text += room->Name + ":";
        for (auto p : room->Inhabitants) {
            text += p->Name;
        }
        text += " ";
    }
    return text;
}

} // namespace

int main() {
    {
        Lab2Data data;
        ConstrainSearch cS(data.persons(), data.rooms());
        auto result = cS.Start(true);
        check(cS.NoOfCalls == 12, "12 calls with optimization");
        check(result.has_value(), "a result with optimization");
        if (result) {
            auto text = describe(*result);
            check(text ==
                      "T18:EIJ T16:K T10:A T15:H T11:B T14:G T12:C T17:D "
                      "T13:F ",
                  "placement with optimization: " + text);
        }
    }
    {
        Lab2Data data;
        ConstrainSearch cS(data.persons(), data.rooms());
        auto result = cS.Start(false);
        check(cS.NoOfCalls == 28, "28 calls without optimization");
        check(result.has_value(), "a result without optimization");
        if (result) {
            auto text = describe(*result);
            check(text ==
                      "T10:A T11:B T12:C T13:E T14:F T15:I T16:J T17:D "
                      "T18:GHK ",
                  "placement without optimization: " + text);
        }
    }
    if (failures == 0) {
        std::cout << "all tests passed" << std::endl;
    }
    return failures == 0 ? 0 : 1;
}
