cmake_minimum_required(VERSION 4.0)
project(Tron)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)

add_executable(TestANSI
  src/EasyANSI.cpp
  src/TestANSI.cpp
)

add_library(TronGame
  src/EasyANSI.cpp
  src/TronGame.cpp
)

add_executable(TronTerminal src/TronTerminal.cpp)
target_link_libraries(TronTerminal PRIVATE TronGame) 



