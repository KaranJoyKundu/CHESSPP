cmake_minimum_required(VERSION 3.16)
project(CHESSPP LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CORE_SOURCES src/ChessPiece.cpp src/Move.cpp src/Board.cpp src/Game.cpp
                 src/SaveManager.cpp src/PgnImporter.cpp src/Scoreboard.cpp)

add_executable(chesspp src/main.cpp src/App.cpp src/Renderer.cpp src/Terminal.cpp src/OOPConceptLab.cpp ${CORE_SOURCES})
target_include_directories(chesspp PRIVATE include)

add_executable(perft_test tests/perft_test.cpp src/ChessPiece.cpp src/Move.cpp src/Board.cpp)
target_include_directories(perft_test PRIVATE include)

add_executable(integration_test tests/integration_test.cpp ${CORE_SOURCES})
target_include_directories(integration_test PRIVATE include)

enable_testing()
add_test(NAME chesspp_perft COMMAND perft_test)
add_test(NAME chesspp_integration COMMAND integration_test WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
