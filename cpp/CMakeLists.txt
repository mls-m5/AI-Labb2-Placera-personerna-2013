# Built from the top-level CMakeLists.txt.

set(NO_BUILD_TESTING ON CACHE BOOL "" FORCE)
set(NO_BUILD_DEMOS ON CACHE BOOL "" FORCE)
add_subdirectory(lib/matgui EXCLUDE_FROM_ALL)

add_library(lab2search STATIC constrainsearch.cpp)
target_include_directories(lab2search PUBLIC .)

add_executable(lab2 lab2.cpp gui.cpp)
target_link_libraries(lab2 PRIVATE lab2search MatGui)

set(LAB2_IMAGES head.gif nosmoke.gif phd.gif professor.gif researcher.gif smoke.gif)

if(EMSCRIPTEN)
    # The web page of the repository (AI-Labb2-Placera-personerna-2013.html)
    set_target_properties(lab2 PROPERTIES OUTPUT_NAME AI-Labb2-Placera-personerna-2013)
    # The images are GIFs
    target_link_options(lab2 PRIVATE
        -sALLOW_MEMORY_GROWTH=1
        "-sSDL2_IMAGE_FORMATS=[\"png\",\"gif\"]")
    foreach(image ${LAB2_IMAGES})
        target_link_options(lab2 PRIVATE
            "SHELL:--preload-file ${PROJECT_SOURCE_DIR}/${image}@${image}")
    endforeach()
    if(WEB_SHELL_FILE)
        target_link_options(lab2 PRIVATE "SHELL:--shell-file ${WEB_SHELL_FILE}")
    endif()
else()
    # The program loads the images from the current directory, as Gui.py did
    foreach(image ${LAB2_IMAGES})
        configure_file(${PROJECT_SOURCE_DIR}/${image} ${CMAKE_BINARY_DIR}/${image} COPYONLY)
    endforeach()
    set_target_properties(lab2 PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

    add_executable(search_test test/search_test.cpp)
    target_link_libraries(search_test PRIVATE lab2search)
    add_test(NAME search_test COMMAND search_test)
endif()
