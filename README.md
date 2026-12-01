# AI-Labb2: Placera personerna (2013)

A lab in an AI course (2013): eleven persons (a head of department,
professors, researchers and PhD students; smokers or not; with many or few
visitors) are placed in nine rooms of different sizes, under constraints:

- a head or a professor does not get a small room and lives alone,
- smokers and non-smokers do not share a room,
- two persons with many visitors do not share a room,
- a room has a place for each of its size (1, 2 or 3).

`ConstrainSearch.py` solves it with a backtracking search; with
optimization it takes the most constrained person first and tries the
rooms that constrain the others least first. `Lab2_python.py` prints the
result and the number of calls and shows it in a Tk window (`Gui.py`).

## C++ version

`cpp/` has the same program in C++, with matgui (a submodule in
`cpp/lib/matgui`) for the window instead of Tk. The Python files are kept
as they were. The search is the same, line by line, and gives the same
result: a test (`cpp/test/search_test.cpp`) checks the placement and the
number of calls (12 with optimization, 28 without) against the Python
program, and the printed text is the same.

## Building

With CMake:

    git submodule update --init --recursive
    cmake -S . -B build
    cmake --build build
    cd build && ./lab2
    ctest --test-dir build

The build copies the images to `build/`; the program loads them from the
current directory, as `Gui.py` did.

For the web, with Emscripten:

    emcmake cmake -S . -B build-web
    cmake --build build-web

This gives `build-web/AI-Labb2-Placera-personerna-2013.html` with the
images preloaded. Set `-DWEB_SHELL_FILE=<file>` to use another Emscripten
shell page.

The Python program needs Python 3 with tkinter: `python3 Lab2_python.py`.

## Status

- Python: the lab was presented in 2013 ("Labben är redan redovisad").
- C++: builds with current gcc and clang, the test passes, and the window
  shows the rooms in a row with a frame for each person (tested under
  Xvfb). The window gets its size after the first frame, since the text is
  measured when it is drawn.
- Differences in the look: matgui draws white text, so the window is dark
  gray instead of Tk's light gray, and the frames are thin lines instead of
  Tk's grooves. `nosmoke.gif` is a transparent image, so non-smokers show
  no picture above them, as in Tk. The spelling "Numuber of calls" in the
  window is from the original.
- Web: not tested in a browser yet.
