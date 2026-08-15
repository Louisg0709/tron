#ifndef TRON_GAME_H
#define TRON_GAME_H

#include <cstddef>
#include <cstdlib>
#include <string>
#include <vector>

enum Colour{
  RED = 1,
  GREEN = 2,
  YELLOW = 3,
  BLUE = 4,
  MAGENTA = 5,
  CYAN = 6,
  BLACK = 0,
  WHITE = 7
};

const Colour GRID_COLOUR = BLACK;

enum Direction{UP, DOWN, LEFT, RIGHT};

class Player{
public:
  Player(size_t initialX, size_t initialY, Direction initialDirection, Colour colour, std::string name);

  Colour PlayerColour;
  Direction CurrentDirection;
  virtual void GetDirection();  
  size_t PosX;
  size_t PosY;
  bool Alive;
  std::string Name;
};

enum StepResultType{
  NOTHING,
  DEATH, //Player(s) has/have died
  END //Someone (or no one) has won
};

struct StepResults{
  StepResultType type;
  std::string text;
};

class Tron{
public:
  Tron(const size_t grid_width, const size_t grid_height, std::vector<Player*> players);
  ~Tron();
  void SetGridAtCoords(size_t x, size_t y, Colour new_colour);
  Colour GetGridAtCoords(size_t x, size_t y);
  size_t GridHeight;
  size_t GridWidth;
//protected:
  Colour* Grid;
  std::vector<Player*> Players;
  StepResults Step();
};

#endif
