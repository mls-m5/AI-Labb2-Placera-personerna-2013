cmake_minimum_required(VERSION 3.22)
project(AI-Labb2-Placera-personerna-2013 CXX)

# The Python program is kept as it is; cpp/ has a C++ version with matgui.

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(WEB_SHELL_FILE "" CACHE FILEPATH "Optional Emscripten shell file")

if(EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX .html)
else()
    enable_testing()
endif()

add_subdirectory(cpp)
