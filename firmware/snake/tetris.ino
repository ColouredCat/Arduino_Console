
#include "console.h"

#define BLOCK_SIZE 4
#define BLOCK_NUM 7
#define DELAY 500
#define DELAY_DECREASE 0.75f
#define MIN_DELAY 250

struct tile{
  unsigned char x, y;
};

// define tetrominos. the first tile is the centre of rotation
const struct tile blocks[BLOCK_NUM][BLOCK_SIZE] = {
{(tile){3, 0}, (tile){3, 1}, (tile){4, 0}, (tile){4, 1}}, // square
{(tile){2, 0}, (tile){3, 0}, (tile){4, 0}, (tile){5, 0}}, // line
{(tile){3, 1}, (tile){3, 0}, (tile){4, 1}, (tile){5, 1}}, // L left
{(tile){5, 1}, (tile){3, 1}, (tile){4, 1}, (tile){5, 0}}, // L right
{(tile){4, 1}, (tile){3, 1}, (tile){4, 0}, (tile){5, 0}}, // zigzag left
{(tile){4, 0}, (tile){3, 0}, (tile){4, 1}, (tile){5, 1}}, // zigzag right
{(tile){4, 1}, (tile){3, 1}, (tile){5, 1}, (tile){4, 0}}}; // T

struct tile current_block[BLOCK_SIZE];
struct tile new_block[BLOCK_SIZE];

float pause = DELAY;
bool can_move_left = true;
bool can_move_right = true;

bool grid[SCREEN_HEIGHT][SCREEN_WIDTH];
short int tick;
short unsigned int score;

short int check_state(){
  // get the current horizontal joystick position
  short int dir;
  int yv = analogRead(VRY_PIN);

  if (yv > HIGH_THRESHOLD && can_move_right){
    //right
    dir = 1;
  } else if (yv < LOW_THRESHOLD && can_move_left){
    //left
    dir = -1;
  } else {
    //neutral
    dir = 0;
  }

  return dir;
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

void rotate_block(){
  draw_block(false); // remove previous block
  unsigned char x, y;
  for (int i = 0; i < BLOCK_SIZE; i++){
    x = current_block[0].x + (current_block[i].y - current_block[0].y);
    y = current_block[0].y + (current_block[i].x - current_block[0].x);
    if (x<0 || x>=SCREEN_HEIGHT || y<0 || y>=SCREEN_WIDTH || grid[x][y]) return;
    new_block[i].x = x;
    new_block[i].y = y;
  }
  for (int i = 0; i < BLOCK_SIZE; i++){
    current_block[i] = new_block[i];
  }
}

void move_block(){
  short int state = check_state();

  for (int i = 0; i < BLOCK_SIZE; i++){
    current_block[i].y++;
    current_block[i].x += state;
  }
}

void draw_block(bool state){
  for (int i = 0; i < BLOCK_SIZE; i++){
    ds.setPoint(current_block[i].x, current_block[i].y, state);
  }
}

bool check_block(){
  bool block_placed = false;
  // confirm if the block's next move is valid
  for (int i = 0; i < BLOCK_SIZE; i++){
    // is the block touching the floor or another block?
    if (current_block[i].y+1 == SCREEN_WIDTH || grid[current_block[i].x][current_block[i].y+1]){
      place_block();
      block_placed = true;
      break;
    } // TODO : Check collisions to the side
  }
  for (int i = 0; i < BLOCK_SIZE; i++){
    // would the block move off of the screen?
    if (current_block[i].x+1 == SCREEN_HEIGHT) {
      can_move_right = false;
      break;
    } else {
      can_move_right = true;
    }
    if (current_block[i].x == 0) {
      can_move_left = false;
      break;
    } else {
      can_move_left = true;
    }
  }
  return block_placed;
}

void draw_grid(){
  for (int x = 0; x < SCREEN_HEIGHT; x++){
    for (int y = 0; y < SCREEN_WIDTH; y++){
      if (grid[x][y]) ds.setPoint(x, y, 1);
    }
  }
}

void remove_line(unsigned char height){
  score++;
  // remove the line
  for (int x = 0; x < SCREEN_HEIGHT; x++){
    grid[x][height] = 0;
  }
  // move down all cells above the removed line
  for (int y = height-1; y > 0; y--){
    for (int x = 0; x < SCREEN_HEIGHT; x++){
      if (grid[x][y]) {
        grid[x][y] = 0;
        grid[x][y+1] = 1;
      }
    }
  }
}

void check_lines(){
  short unsigned int count;
  for (int y = 0; y < SCREEN_WIDTH; y++){
    count = 0;
    for (int x = 0; x < SCREEN_HEIGHT; x++){
      if (grid[x][y]) count++;
    }
    if (count == 8) {
      remove_line(y);
    }
  }
}

void reset_tetris(){
  score = 0;
  reset_block();
}

void tetris_loop(){
  draw_block(true);
  bool block_placed = check_block();
  
  // block falls faster if the joystick is down
  if (analogRead(VRX_PIN) < LOW_THRESHOLD){
    tick = pause/4;
  } else {
    tick = pause;
  }

  // check every tick for a button press
  while (tick>0){
    if (digitalRead(BUTTON_PIN) == 0){
      rotate_block();
      while (digitalRead(BUTTON_PIN) == 0){
        delay(1);
        tick--;
      }
    }
    delay(1);
    tick--;
  }
  
  // gradually decrease delay over time
  if (pause > MIN_DELAY) pause -= DELAY_DECREASE;

  draw_block(false); // remove just the block
  move_block();
  check_lines();
  if (block_placed){ //refresh the display on placing a block
    ds.clear();
    draw_grid();
  }
}