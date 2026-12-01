// C++ version of Lab2_python.py: places the persons in the rooms, prints
// the result and shows it in a window.

#include "constrainsearch.h"
#include "gui.h"
#include "lab2data.h"
#include "matgui/application.h"
#include "matgui/window.h"
#include <SDL2/SDL.h>
#include <iostream>

using namespace matgui;

int main(int argc, char **argv) {
    static Lab2Data data;

    ConstrainSearch cS(data.persons(), data.rooms());
    auto result = cS.Start(true);
    std::cout << "Number of calls: " << cS.NoOfCalls << std::endl;

    if (result) {
        for (auto r : *result) {
            r->Print();
        }
    }
    std::cout.flush();

    static Application app(argc, argv);

    // The window is made for the result, as Tk does
    static Window window("tk", 1200, 300);
    window.style.fill.color(.15, .15, .15);
    window.updateStyle();

    auto resultView = window.createChild<ResultView>();
    if (result) {
        for (auto r : *result) {
            resultView->AddRoom(r);
        }
    }
    resultView->ShowInfo("Numuber of calls: " + std::to_string(cS.NoOfCalls));

    // Tk makes the window as large as its content. The text is measured
    // when it is drawn, so the window gets its size after the first frame.
    resultView->sizeChanged = [](double width, double height) {
        auto w = static_cast<int>(width);
        auto h = static_cast<int>(height);
        if (auto sdlWindow = SDL_GL_GetCurrentWindow()) {
            SDL_SetWindowSize(sdlWindow, w, h);
        }
        window.onResize(w, h);
    };

    app.mainLoop();
}
