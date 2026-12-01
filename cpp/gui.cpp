#include "gui.h"
#include "matgui/draw.h"
#include "matgui/font.h"
#include "matgui/paint.h"
#include <algorithm>

using namespace matgui;

namespace {

// PhotoImage.subsample(4, 4): a quarter of the size of the images
constexpr double imageScale = 1. / 4;
constexpr double imageWidth = 400 * imageScale;
constexpr double statusHeight = 640 * imageScale;
constexpr double smokeHeight = 200 * imageScale;

// Space around the content of a frame, and the margin of the window
constexpr double padding = 4;

std::unique_ptr<FontView> makeText(std::string text) {
    auto view = std::make_unique<FontView>(text);
    view->font(Font(30)); // as matgui's Label
    view->alignment(FontView::Left);
    return view;
}

} // namespace

ResultView::ResultView()
    : SmokePhoto("smoke.gif")
    , NoSmokePhoto("nosmoke.gif") {
    TypeDictionary[Person::Head] = Texture("head.gif");
    TypeDictionary[Person::Professor] = Texture("professor.gif");
    TypeDictionary[Person::Researcher] = Texture("researcher.gif");
    TypeDictionary[Person::PhD] = Texture("phd.gif");
}

void ResultView::AddRoom(Room *room) {
    auto roomInfo = std::string{roomSizeName(room->RoomSize)};
    auto frame = RoomFrame{makeText(room->Name + " (" + roomInfo + ")"), {}};
    for (auto person : room->Inhabitants) {
        auto extraInfo = std::string{};
        if (person->Visitors == Person::Many) {
            extraInfo = " (many)";
        }
        frame.persons.push_back({makeText(person->Name + extraInfo),
                                 person->Status,
                                 person->Smoking == Person::Smoker});
    }
    rooms.push_back(std::move(frame));
}

void ResultView::ShowInfo(std::string text) {
    info = makeText(text);
}

double ResultView::roomWidth(const RoomFrame &room) const {
    auto width = padding;
    for (auto &person : room.persons) {
        auto personWidth =
            std::max<double>(imageWidth, person.title->width() + padding * 2) +
            padding * 2;
        width += personWidth + padding;
    }
    return std::max<double>(width, room.title->width() + padding * 4);
}

double ResultView::roomHeight() const {
    auto lineHeight = 16.;
    auto personHeight =
        lineHeight + smokeHeight + statusHeight + padding * 2;
    return lineHeight + personHeight + padding * 2;
}

double ResultView::neededWidth() const {
    auto width = padding * 2;
    for (auto &room : rooms) {
        width += roomWidth(room);
    }
    return width;
}

double ResultView::neededHeight() const {
    return padding * 2 + roomHeight() + 24;
}

void ResultView::drawFrame(
    double x, double y, double width, double height, FontView &title) {
    // A frame with its title on the top line, like Tk's LabelFrame
    auto lineHeight = 16.;
    auto top = y + lineHeight / 2;
    auto paint = Paint{};
    paint.line.color(.6, .6, .6);
    auto titleStart = x + padding * 2;
    auto titleEnd = titleStart + title.width() + padding;
    paint.drawLine(x, top, titleStart - padding / 2, top);
    paint.drawLine(std::min(titleEnd, x + width), top, x + width, top);
    paint.drawLine(x + width, top, x + width, y + height);
    paint.drawLine(x + width, y + height, x, y + height);
    paint.drawLine(x, y + height, x, top);
    title.draw(titleStart, top);
}

void ResultView::draw() {
    auto lineHeight = 16.;
    auto x = this->x() + padding;
    auto y = this->y() + padding;
    auto firstRoomWidth = 0.;
    for (auto &room : rooms) {
        auto width = roomWidth(room);
        if (firstRoomWidth == 0) {
            firstRoomWidth = width;
        }
        drawFrame(x, y, width, roomHeight(), *room.title);

        auto px = x + padding;
        auto py = y + lineHeight + padding;
        for (auto &person : room.persons) {
            auto personWidth = std::max<double>(
                                   imageWidth, person.title->width() + padding * 2) +
                               padding * 2;
            auto personHeight =
                lineHeight + smokeHeight + statusHeight + padding * 2;
            drawFrame(px, py, personWidth, personHeight, *person.title);

            auto ix = px + (personWidth - imageWidth) / 2;
            auto iy = py + lineHeight + padding;
            drawTextureRect({ix, iy},
                            0,
                            imageWidth,
                            smokeHeight,
                            person.smoker ? SmokePhoto : NoSmokePhoto,
                            DrawStyle::OrigoTopLeft);
            drawTextureRect({ix, iy + smokeHeight},
                            0,
                            imageWidth,
                            statusHeight,
                            TypeDictionary[person.status],
                            DrawStyle::OrigoTopLeft);
            px += personWidth + padding;
        }
        x += width;
    }

    // In row 2, column 0 of the grid: centered under the first room
    if (info) {
        auto infoX = this->x() + padding + (firstRoomWidth - info->width()) / 2;
        info->draw(std::max(infoX, this->x() + padding),
                   y + roomHeight() + lineHeight);
    }

    if (sizeChanged &&
        (neededWidth() != width() || neededHeight() != height())) {
        sizeChanged(neededWidth(), neededHeight());
    }
}
