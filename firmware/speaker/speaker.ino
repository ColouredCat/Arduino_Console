
#define SPEAKER_PIN 9
#include "pitches.h"

void setup(){
  tone(SPEAKER_PIN, 65, 150); // C2
  tone(SPEAKER_PIN, 247, 100); // B3
  delay(100);
  tone(SPEAKER_PIN, 262, 200); // C4
}

void loop() {
  delay(1000);
}
