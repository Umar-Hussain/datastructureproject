cmake_minimum_required(VERSION 3.10)
project(XonixGame CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

set(SRC_DIR ${CMAKE_SOURCE_DIR}/DataStructuresProject/DataStructuresProject)
file(GLOB SOURCES ${SRC_DIR}/*.cpp)

add_executable(xonix ${SOURCES})
target_link_libraries(xonix sfml-graphics sfml-window sfml-system)

# The game loads images, fonts and its save files relative to the working directory.
file(COPY ${SRC_DIR}/images ${SRC_DIR}/Empty.png ${SRC_DIR}/users.txt ${SRC_DIR}/scores.txt
     DESTINATION ${CMAKE_BINARY_DIR})
