#include <iostream>
#include "EasyANSI.h"

int main(){
  GraphicsMode titleStyle[] = {BLUE_FOREGROUND, UNDERLINE_TEXT, BOLD_TEXT,BLINKING_TEXT}; 
  GraphicsMode randomStyle[] = {GREEN_FOREGROUND, WHITE_BACKGROUND};  

  ClearScreen();
  GoHome();
  SetGraphics(titleStyle, 4);
  std::cout << "Hello World";
  ResetGraphics();
  GoToPos(15, 5);
  std::cout << "Test";
  GoToPos(19, 6);
  SetGraphics(randomStyle, 2);
  std::cout << "Lorem Ipsum Dolor";
  ResetGraphics();
  return 1;
}
