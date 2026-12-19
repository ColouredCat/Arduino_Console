
#include "console.h"

bool game = false;
bool playing = true;

void update_state(){
  //read analouge volatage from joystick
  int xv = analogRead(VRX_PIN);
  int yv = analogRead(VRY_PIN);

  if (xv < LOW_THRESHOLD || xv > HIGH_THRESHOLD){
    //text_ds.displayReset();
    game = !game;
  }

  Serial.println(xv);
  Serial.println(yv);

  delay(1);
}

void setup(){
  Serial.begin(9600);

  ds.begin();
  ds.control(ds.INTENSITY, 5);
  text_ds.begin();
  text_ds.setIntensity(2);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  randomSeed(analogRead(5));
}

void loop(){
  game = true;
  /*while (digitalRead(BUTTON_PIN) != 0) {
    update_state();
    if (text_ds.displayAnimate()) {
      if (!game){
        text_ds.displayText("SNAKE", PA_CENTER, 100, 2500, PA_SCROLL_DOWN, PA_SCROLL_DOWN);
      } else {
        text_ds.displayText("TETRIS", PA_CENTER, 100, 2500, PA_SCROLL_DOWN, PA_SCROLL_DOWN);
      }
    }
  }*/
  if (game){
    reset_tetris();
  } else {
    reset_snake();
  }
  while (playing){
    if (game){
      tetris_loop();
    } else {
      snake_loop();
    }
  }
}