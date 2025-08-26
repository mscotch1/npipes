cmake_minimum_required(VERSION 3.15)
project(npipes CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SRC src/main.cpp)
add_executable(${PROJECT_NAME} ${SRC})

if(WIN32)
    find_package(Curses REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE PDCurses::PDCurses)
else()
    find_package(Curses REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${CURSES_LIBRARIES})
endif()
