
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

  Serial.println(xv);
  Serial.println(yv);
  return state;
}

void reset_block(){
  int num = random(0, BLOCK_NUM);
  for (int i = 0; i < BLOCK_SIZE; i++){
    current_block[i] = blocks[num][i];
  }
}

void update_block(){
  struct joystick_state state = check_state();

  if (state.down == true){
    speed = SPEED/4;
  } else {
    speed = SPEED;
  }

  for (int i = 0; i < BLOCK_SIZE; i++){
    current_block[i].y++;
    current_block[i].x += state.dir;
    ds.setPoint(current_block[i].x, SCREEN_WIDTH - current_block[i].y, true);
  }
}

void reset_tetris(){
  reset_block();
}

void tetris_loop(){
  ds.clear();
  update_block();
  delay(speed);
}