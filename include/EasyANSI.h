#ifndef EASYANSI_H 
#define EASYANSI_H

#include <cstdlib>
#include <termios.h>

enum GraphicsMode{
  BLACK_FOREGROUND = 30,
  RED_FOREGROUND = 31,
  GREEN_FOREGROUND = 32,
  YELLOW_FOREGROUND = 33,
  BLUE_FOREGROUND = 34,
  MAGENTA_FOREGROUND = 35,
  CYAN_FOREGROUND = 36,
  WHITE_FOREGROUND = 37,
  DEFAULT_FOREGROUND = 39,

  BLACK_BACKGROUND = 40,
  RED_BACKGROUND = 41,
  GREEN_BACKGROUND = 42,
  YELLOW_BACKGROUND = 43,
  BLUE_BACKGROUND = 44,
  MAGENTA_BACKGROUND = 45,
  CYAN_BACKGROUND = 46,
  WHITE_BACKGROUND = 47,
  DEFAULT_BACKGROUND = 49,

  BOLD_TEXT = 1,
  DIM_TEXT = 2,
  RESET_DIM_BOLD = 22,

  ITALIC_TEXT = 3, 
  RESET_ITALIC = 23,

  BLINKING_TEXT = 5,
  RESET_BLINKING = 25,

  UNDERLINE_TEXT = 4,
  RESET_UNDERLINE = 24,

  INVERSE_TEXT = 7,
  RESET_INVERSE = 27,

  INVISIBLE_TEXT = 8,
  RESET_INVISIBLE = 28,

  STRIKETHROUGH_TEXT = 9,
  RESET_STRIKETHROUGH = 29

};


void EnterAlternativeBuffer();
void ExitAlternativeBuffer();

void EnterNoInput(struct termios &original);
void ExitNoInput(struct termios &original);
void HideCursor();
void ShowCursor();

void SetGraphics(const GraphicsMode *modes, const size_t length);
void ResetGraphics();

void ClearScreen();
void GoHome();
void GoToPos(unsigned int collum, unsigned int row);

#endif
