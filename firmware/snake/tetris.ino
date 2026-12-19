
#include "console.h"

#define BLOCK_SIZE 4
#define BLOCK_NUM 7
#define SPEED 500

struct tile{
  unsigned char x, y;
};

struct joystick_state{
  short int dir; 
  bool down; 
  bool button;
};

const struct tile blocks[BLOCK_NUM][BLOCK_SIZE] = {
{(tile){3, 0}, (tile){3, 1}, (tile){4, 0}, (tile){4, 1}},
{(tile){2, 0}, (tile){3, 0}, (tile){4, 0}, (tile){5, 0}},
{(tile){3, 0}, (tile){3, 1}, (tile){4, 1}, (tile){5, 1}},
{(tile){5, 0}, (tile){3, 1}, (tile){4, 1}, (tile){5, 1}},
{(tile){3, 1}, (tile){4, 1}, (tile){4, 0}, (tile){5, 0}},
{(tile){3, 0}, (tile){4, 0}, (tile){4, 1}, (tile){5, 1}},
{(tile){3, 1}, (tile){4, 1}, (tile){5, 1}, (tile){4, 0}}};

struct tile current_block[BLOCK_SIZE];
short unsigned int speed = SPEED;

bool grid[SCREEN_HEIGHT][SCREEN_WIDTH];

struct joystick_state check_state(){
  struct joystick_state state;
  //read analouge volatage from joystick
  int xv = analogRead(VRX_PIN);
  int yv = analogRead(VRY_PIN);

  if (yv > HIGH_THRESHOLD){
    //left
    state.dir = -1;
  } else if (yv < LOW_THRESHOLD){
    //right
    state.dir = 1;
  } else {
    //neutral
    state.dir = 0;
  }

  state.down = (xv < LOW_THRESHOLD);
  state.button = (digitalRead(BUTTON_PIN) == 0);

  //Serial.println(xv);
  //Serial.println(yv);
  return state;
}

void reset_block(){
  int num = random(0, BLOCK_NUM);
  for (int i = 0; i < BLOCK_SIZE; i++){
    current_block[i] = blocks[num][i];
  }
}

void place_block(){
  for (int i = 0; i < BLOCK_SIZE; i++){
    grid[current_block[i].x][current_block[i].y] = 1;
  }
  reset_block();
}

void move_block(){
  struct joystick_state state = check_state();

  if (state.down == true){
    speed = SPEED/4;
  } else {
    speed = SPEED;
  }

  if (state.button){
    Serial.println("rotate");
  }

  for (int i = 0; i < BLOCK_SIZE; i++){
    current_block[i].y++;
    current_block[i].x += state.dir;

    if (current_block[i].y == SCREEN_WIDTH || grid[current_block[i].x][current_block[i].y+1]) {
      place_block();
      return;
    }
  }
}

void draw_block(){
  for (int i = 0; i < BLOCK_SIZE; i++){
    ds.setPoint(current_block[i].x, current_block[i].y, 1);
  }
}

void draw_grid(){
  for (int x = 0; x < SCREEN_HEIGHT; x++){
    for (int y = 0; y < SCREEN_WIDTH; y++){
      if (grid[x][y]) ds.setPoint(x, y, 1);
    }
  }
}

void reset_tetris(){
  reset_block();
}

void tetris_loop(){
  draw_grid();
  draw_block();
  move_block();
  delay(speed);
  ds.clear();
}