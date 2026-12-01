cmake_minimum_required(VERSION 3.16)
project(NBAPlayerStatisticsManager LANGUAGES CXX)
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

FetchContent_MakeAvailable(googletest)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(nba_code code_1/code.cpp)
target_include_directories(nba_code PUBLIC code_1)
add_executable(nba_app app_1/main_1.cpp)
target_link_libraries(nba_app PRIVATE nba_code)
include(CTest)
if(BUILD_TESTING)
    add_executable(nba_tests tests/test.cpp)
    target_link_libraries(nba_tests PRIVATE nba_code GTest::gtest_main)
    target_compile_definitions(nba_tests PRIVATE NBA_CSV_PATH="${CMAKE_CURRENT_SOURCE_DIR}/data/nba_players.csv")
    include(GoogleTest)
    gtest_discover_tests(nba_tests)
endif()
