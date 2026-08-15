#include <TronGame.h>
#include "TronTerminal.h"
#include <EasyANSI.h>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <sys/types.h>
#include <termios.h>
#include <stdio.h>
#include <unistd.h>
#include <vector>
#include <sstream>
#include <chrono>
#include <thread>

std::vector<char>* Human::CurrentInputs = nullptr;

void DrawGrid(const Colour* grid, const size_t width, const size_t height){
  ResetGraphics();
  //Draw top border
  const GraphicsMode BorderStyle[] = {DEFAULT_BACKGROUND, static_cast<GraphicsMode>(FOREGROUND_BASE + BORDER_COLOUR)};
  SetGraphics(BorderStyle, 2);
  GoToPos(GRID_START_COLLUM - 1, GRID_START_ROW-1);
  for (size_t i = 0; i < width + 2; i++){std::cout<<"▄";}
  //Draw bottom border (if not part of grid)
  if ((height % 2) == 0){
    GoToPos(GRID_START_COLLUM - 1, GRID_START_ROW+(height)/2);
    for (size_t i = 0; i < width + 2; i++){std::cout<<"▀";}
  }
  //Left Border
  for (size_t i = 0; i< (height/2) + height%2; i++){
    GoToPos(GRID_START_COLLUM-1, GRID_START_ROW+i);
    std::cout << "█";
  }
  //Right border
  for (size_t i = 0; i<height/2 + height%2; i++){
    GoToPos(GRID_START_COLLUM+width, GRID_START_ROW+i);
    std::cout << "█";
  }
  
  //All the logic above could be placed into separate function to improve efficiency of code

  //DrawGrid
  GoToPos(GRID_START_COLLUM, GRID_START_ROW);
  for (size_t row = 0; row < height; row+=2){
    for (size_t collum = 0; collum < width; collum+=1){
      GraphicsMode Top = static_cast<GraphicsMode>(FOREGROUND_BASE + grid[row*width+collum]);
      GraphicsMode Bottom = static_cast<GraphicsMode>(BACKGROUND_BASE + BORDER_COLOUR); //Bottom Border
      if((row+1)<height){
        Bottom = static_cast<GraphicsMode>(BACKGROUND_BASE + grid[(row+1)*width+collum]);
      }
      const GraphicsMode style[] = {Top, Bottom};
      SetGraphics(style, 2);
      GoToPos(GRID_START_COLLUM+collum, GRID_START_ROW+row/2);
      std::cout << "▀";
      ResetGraphics();
    }
  }
  std::cout << std::flush;
}

void WriteDebugMessages(std::vector<std::string> messages){
  SetGraphics(DEBUG_STYLES, NUM_DEBUG_STYLES);
  for (size_t index = 0; index<messages.size(); index++){
    GoToPos(GRID_START_COLLUM+GridWidth+5,GRID_START_ROW+index);
    std::cout << messages[index];
  }
  std::cout << std::flush;
  ResetGraphics();
}

int main(){ 
  //Let user set num humans, num bots 

  //Go into game mode (user can't type)
  EnterAlternativeBuffer();
  HideCursor();
  struct termios original_termios;
  EnterNoInput(original_termios);
  ClearScreen();
  GoToPos(GRID_START_COLLUM, 1);
  SetGraphics(TITLE_STYLES, NUM_TITLE_STYLES);
  std::cout << "Tron: Terminal Edition";
  ResetGraphics();

  SetGraphics(INFO_STYLES, NUM_INFO_STYLES);
  GoToPos(GRID_START_COLLUM, GRID_START_ROW+(GridHeight+1)/2+1);
  std::cout << "Press 'q' to quit." << std::flush;

  //Create players
  std::vector<Player*> players;
  Player t2 = Player(GridWidth-4, 15, LEFT, RED, "CLU");
  Player t1 = Player(3, 15, DOWN, BLUE, "Tron");

  //players.push_back(&t1); players.push_back(&t2);
  
  //Create Humans
  Human::CurrentInputs = nullptr;
  Human player1 = Human('w', 's', 'a', 'd', 3, GridHeight/2, RIGHT, BLUE, "Player 1");
  players.push_back(&player1);

  Human player2 = Human('i', 'k', 'j', 'l',GridWidth-4,GridHeight/2, LEFT, RED, "Player 2");
  players.push_back(&player2);
  //TODO

  //Create BOTS 
  //TODO

  //Create Game
  Tron GameInstance = Tron(GridWidth, GridHeight, players);
  //DrawGrid
  DrawGrid(GameInstance.Grid, GridWidth, GridHeight);

  //Main loop
  int64_t LastFrametime = 0;
  bool playing = true;
  bool noQuit = true;
  while(playing || noQuit){
    Timer timer = Timer();
    std::vector<std::string> debugMessages;

    //Get inputs
    char c;
    std::vector<char> in;
    Human::CurrentInputs = &in;
    std::ostringstream inputDebug;
    inputDebug << "\x1b[0KCurrent inputs: ";
    while(read(STDIN_FILENO, &c, 1) > 0){
      in.push_back(c);
      inputDebug << c << ",";
    }
    #ifdef DETAILED_DEBUG_TIMINGS
    std::ostringstream getInputTime;
    getInputTime << "Finished retrieving inputs at: " << timer.GetTime();
    debugMessages.push_back(getInputTime.str());
    #endif

    debugMessages.push_back(inputDebug.str());
    //General commands
    for (size_t index = 0; index<in.size(); index++){
      if (in[index] == 'q'){ playing = false; noQuit = false; }
    }

    #ifdef DETAILED_DEBUG_TIMINGS
    std::ostringstream processCommandsTime;
    processCommandsTime << "Finished processing commands at: " << timer.GetTime();
    debugMessages.push_back(processCommandsTime.str());
    #endif
    if(playing){
      //Step game forward and handle result
      StepResults result = GameInstance.Step();
      switch (result.type) {
        case NOTHING: break;
        case DEATH:
          GoToPos(GRID_START_COLLUM, 2);
          SetGraphics(RESULTS_STYLES, NUM_RESULTS_STYLES);
          std::cout << "\x1b[0K" << result.text;
          ResetGraphics();
          break;
        case END:
          GoToPos(GRID_START_COLLUM,2);
          SetGraphics(RESULTS_STYLES, NUM_RESULTS_STYLES);
          std::cout << "\x1b[0K" << result.text;
          playing = false;
          break;
      }  
    }

    //Redraw grid
    DrawGrid(GameInstance.Grid, GridWidth, GridHeight);

    #ifdef DETAILED_DEBUG_TIMINGS
    std::ostringstream drawGridTime;
    drawGridTime << "Finished drawing grid at: " << timer.GetTime();
    debugMessages.push_back(drawGridTime.str());
    #endif

    //Add frame time debug info to messages
    std::ostringstream frametimeDebug;
    frametimeDebug << "\x1b[0KLast Frametime: " << LastFrametime << "  Target: " << TARGET_FRAMETIME;
    debugMessages.push_back(frametimeDebug.str());

    #ifdef DEBUG_MODE
    WriteDebugMessages(debugMessages);
    #endif

    LastFrametime = timer.GetTime();
    if (LastFrametime<TARGET_FRAMETIME) std::this_thread::sleep_for(std::chrono::milliseconds(TARGET_FRAMETIME-LastFrametime));
  }
  

  //Exit
  ShowCursor();
  ExitNoInput(original_termios);
  ExitAlternativeBuffer();
}

Timer::Timer(){
  StartTime = std::chrono::steady_clock::now();
}
int64_t Timer::GetTime(){
  return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-StartTime).count();
}

void Human::GetDirection() {
  std::vector<char> in = *CurrentInputs;
  bool alreadyChanged = false;
  for (size_t index = 0; index < in.size(); index++){
    if (in[index] == Up && CurrentDirection!=DOWN){ CurrentDirection = UP; alreadyChanged = true;}
    else if (in[index] == Down && (CurrentDirection!=UP) && (!alreadyChanged)){ CurrentDirection = DOWN;alreadyChanged = true;}
    else if (in[index] == Left && (CurrentDirection!=RIGHT) && (!alreadyChanged)){ CurrentDirection = LEFT;alreadyChanged = true;}
    else if (in[index] == Right && (CurrentDirection!=LEFT)&& (!alreadyChanged)){ CurrentDirection = RIGHT;alreadyChanged = true;}
  }
}
