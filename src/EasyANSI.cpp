#include "EasyANSI.h"

#include <iostream>
#include <termios.h>
#include <unistd.h>

void EnterAlternativeBuffer(){ std::cout << "\x1b[?1049h"; }
void ExitAlternativeBuffer(){ std::cout << "\x1b[?1049l"; }

void EnterNoInput(struct termios &original){
  struct termios raw; //dont really understant termios. Should learn this later
  tcgetattr(STDIN_FILENO, &original);
  raw = original;
  raw.c_lflag &= ~(ICANON | ECHO | ISIG);
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void ExitNoInput(struct termios &original){
  tcsetattr(STDIN_FILENO, TCSANOW, &original);
}

void HideCursor(){std::cout << "\x1b[?25l"; }
void ShowCursor(){std::cout << "\x1b[?25h"; }

void SetGraphics(const GraphicsMode *modes, const size_t length){
  if (length<1){
    std::cerr << "Must be item in modes array";
    return ;
  }
  std::cout << "\x1b[" << modes[0];
  for (size_t index = 1; index<length; index++){
    std::cout << ";" << modes[index];
  }
  std::cout << "m";
}

void ResetGraphics(){
  GraphicsMode modes[] = {DEFAULT_FOREGROUND, DEFAULT_BACKGROUND, RESET_DIM_BOLD, RESET_ITALIC, RESET_BLINKING, RESET_UNDERLINE, RESET_INVERSE, RESET_INVISIBLE, RESET_STRIKETHROUGH};
  SetGraphics(modes, 9);
}

void ClearScreen(){ std::cout << "\x1b[2J"; }
void GoHome(){ std:: cout << "\x1b[H"; }
void GoToPos(unsigned int collum, unsigned int row){
  std::cout << "\x1b[" << row << ";" << collum << "H";
}


