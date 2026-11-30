cmake_minimum_required(VERSION 3.28)

SET(PROJECT_NAME img2ano)
SET(EXECUTABLE_NAME ${PROJECT_NAME})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_FLAGS "-O3")

include_directories(include)


#dé - commenter pour build proprement
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# commenter pour build proprement
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

file(GLOB_RECURSE SOURCES src/*.cpp)
file(COPY ${CMAKE_CURRENT_LIST_DIR}/res
       DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})


find_package(raylib 6.0 REQUIRED) # Requires at least version 6.0

add_executable(${EXECUTABLE_NAME} ${SOURCES})
target_link_libraries(${PROJECT_NAME} raylib)