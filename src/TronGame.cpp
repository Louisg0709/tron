#include "TronGame.h"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>

Tron::Tron(const size_t grid_width, const size_t grid_height, std::vector<Player*> players){
  GridWidth = grid_width; GridHeight = grid_height;
  Grid = new Colour[grid_width*grid_height];
  for (size_t i = 0; i < grid_width*grid_height; i++){
    Grid[i] = GRID_COLOUR;
  }
  Players = players;

  for (size_t index = 0; index<players.size(); index++){
    size_t x = players[index]->PosX;
    size_t y = players[index]->PosY;
    if (x >= grid_width || y >= grid_height) std::cerr << "Player initial coords are out of bound";
    Grid[y*grid_width+x] = players[index]->PlayerColour;
  }
}

Tron::~Tron(){
  delete[] Grid;
}

StepResults Tron::Step(){
  std::vector<size_t> deadPlayers;
  for (size_t index = 0; index<Players.size(); index++){
    Player* current = Players[index];
    if (current->Alive == true){
      current->GetDirection();
      size_t newX, newY;
      switch (current->CurrentDirection){
        case UP:
          newX = current->PosX;
          newY = current->PosY-1;
          break;
        case DOWN:
          newX = current->PosX;
          newY = current->PosY+1;
          break;
        case LEFT:
          newX = current->PosX - 1;
          newY = current->PosY;
          break;
        case RIGHT:
          newX = current->PosX + 1;
          newY = current->PosY;
          break;
      }
      //Check new coords within boundary
      if(newX >= GridWidth || newY >= GridHeight){
        current->Alive = false;
      }else{
        if (GetGridAtCoords(newX, newY) != GRID_COLOUR){
          current->Alive = false;
        }
      }
      if (current->Alive == false){
        deadPlayers.push_back(index);
      }else{
        current->PosX = newX;
        current->PosY = newY;
        SetGridAtCoords(newX, newY, current->PlayerColour);
      }
    }
  }
  //Check for headon collisions
  //IMPORTANT
  //Implement results is also IMPORTANT!!!
  StepResults results;
  if (deadPlayers.size()==0){
    results.type = NOTHING;
  }else{
    std::vector<Player*> living;
    for (size_t i = 0; i<Players.size(); i++){
      if (Players[i]->Alive) living.push_back(Players[i]);
    }
    if (living.size() == 0){
      results.type = END;
      results.text = "Draw...";
    }else if(living.size() == 1){
      results.type = END;
      std::ostringstream text;
      text << living[0]->Name << " Wins!";
      results.text = text.str();
    }else{
      results.type = DEATH;
      std::ostringstream text;
      if (deadPlayers.size() == 1){
        text << Players[deadPlayers[0]]->Name << " has died.";
      }else{
        text << Players[deadPlayers[0]]->Name;
        for(size_t i = 1; i < deadPlayers.size()-1; i++){
          text << ", " << Players[deadPlayers[i]]->Name;
        }
        text << " and " << Players[deadPlayers[deadPlayers.size()-1]]->Name << " have died.";
      }
      results.text = text.str();
    }
  }
  return results;
}

void Tron::SetGridAtCoords(size_t x, size_t y, Colour new_colour){
  Grid[y*GridWidth+x] = new_colour;
}

Colour Tron::GetGridAtCoords(size_t x, size_t y){
  return Grid[y*GridWidth+x];
}

Player::Player(size_t initialX, size_t initialY, Direction initialDirection, Colour colour, std::string name){
  PosX = initialX;
  PosY = initialY;
  CurrentDirection = initialDirection;
  PlayerColour = colour;
  Alive = true;
  Name = name;
}

void Player::GetDirection(){
  //does nothing 
  //Just here for testing purposes
  //sub classes should be made that implement this
}
