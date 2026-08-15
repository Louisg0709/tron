#ifndef TRON_TERMINAL_H
#define TRON_TERMINAL_H

#include "TronGame.h"
#include <cstdint>
#include <string>
#include <vector>
#include <chrono>
#include "EasyANSI.h"

#define DEBUG_MODE
//#define DETAILED_DEBUG_TIMINGS

const size_t GridHeight = 75;  //Might make these inputs later
const size_t GridWidth = 120;  //Might make these inputs later

const int FOREGROUND_BASE = 30;
const int BACKGROUND_BASE = 40;

const int GRID_START_ROW = 4;
const int GRID_START_COLLUM = 8;

const GraphicsMode TITLE_STYLES[] = {RED_FOREGROUND, UNDERLINE_TEXT, BOLD_TEXT};
const size_t NUM_TITLE_STYLES = 3;

const GraphicsMode INFO_STYLES[]= {RED_FOREGROUND, ITALIC_TEXT, BOLD_TEXT};
const size_t NUM_INFO_STYLES = 3;

const GraphicsMode DEBUG_STYLES[] = {YELLOW_FOREGROUND, DIM_TEXT};
const size_t NUM_DEBUG_STYLES = 2;

const GraphicsMode RESULTS_STYLES[] = {BLUE_FOREGROUND};
const size_t NUM_RESULTS_STYLES = 1;

const Colour BORDER_COLOUR = RED;

const int64_t TARGET_FRAMETIME = 35;  //in ms


void DrawGrid(const Colour* grid, const size_t width, const size_t height);

class Human : public Player{
public:
  static std::vector<char> *CurrentInputs;
  Human(char up, char down, char left, char right, size_t initialX, size_t initialY, Direction initialDirection, Colour colour, std::string name) : 
    Up(up), Down(down), Left(left), Right(right), Player(initialX, initialY, initialDirection, colour, name){};
  void GetDirection() override;

protected:
  char Up;
  char Down;
  char Left;
  char Right;
};

void WriteDebugMessages(std::vector<std::string> messages);

class Timer{
private:
  std::chrono::time_point<std::chrono::steady_clock> StartTime;
public:
  Timer();
  int64_t GetTime();
};

#endif
