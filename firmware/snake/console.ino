
#include "console.h"

void setup(){
  Serial.begin(9600);

  ds.begin();
  ds.control(ds.INTENSITY, 5);
  text_ds.begin();
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  randomSeed(analogRead(5));
  reset_game();
}

void loop(){
  snake_loop();
}