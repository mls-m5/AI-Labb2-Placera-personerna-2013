// C++ version of Gui.py with matgui: shows the rooms in a row, each with a
// frame for every person in it (smoker or not, and the person's status).
#pragma once

#include "matgui/fontview.h"
#include "matgui/texture.h"
#include "matgui/view.h"
#include "room.h"
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

class ResultView : public matgui::View {
public:
    ResultView();

    void AddRoom(Room *room);
    void ShowInfo(std::string text);

    // The size the window needs for the rooms and the info text.
    double neededWidth() const;
    double neededHeight() const;

    void draw() override;

    // Called after a draw when the rooms and the text need another size
    // than the view has (the text is measured when it is first drawn).
    std::function<void(double, double)> sizeChanged;

private:
    struct PersonFrame {
        std::unique_ptr<matgui::FontView> title;
        Person::StatusEnum status;
        bool smoker;
    };

    struct RoomFrame {
        std::unique_ptr<matgui::FontView> title;
        std::vector<PersonFrame> persons;
    };

    double roomWidth(const RoomFrame &room) const;
    double roomHeight() const;
    void drawFrame(double x,
                   double y,
                   double width,
                   double height,
                   matgui::FontView &title);

    std::vector<RoomFrame> rooms;
    std::unique_ptr<matgui::FontView> info;
    std::map<int, matgui::Texture> TypeDictionary;
    matgui::Texture SmokePhoto;
    matgui::Texture NoSmokePhoto;
};
