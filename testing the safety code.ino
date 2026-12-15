// ===============================================================
// SAFETY SWITCH TEST
// Checks that the pin 7 safety switch can turn the mouse ON and OFF.
// Wiring: jumper wire from pin 7 to 3.3V  -> mouse ON
//         jumper wire from pin 7 to GND   -> mouse OFF
// No EMG circuit is needed for this test.
// ===============================================================

#include <Mouse.h>   // Arduino library that lets the Leonardo act as a USB mouse

const int switchPin = 7;   // the pin we use as our ON/OFF switch
int direction = 1;         // +1 = move right, -1 = move left (used for the test movement)

// setup() runs ONCE when the Arduino turns on or after uploading
void setup() {
  pinMode(switchPin, INPUT);   // pin 7 READS a voltage (it is an input)
  pinMode(13, OUTPUT);         // pin 13 is the built-in LED, we turn it on/off
  Serial.begin(9600);          // starts serial monitor
  Mouse.begin();               // start acting as a mouse
}

// loop() runs AGAIN AND AGAIN forever
void loop() {

  // SAFETY CHECK 
  // digitalRead gives LOW if pin 7 is at 0 V (GND) and HIGH if it is at 3.3 V
  if (digitalRead(switchPin) == LOW) {
    digitalWrite(13, LOW);           // LED off = mouse is OFF
    Serial.println("Mouse OFF");     // show the state on the Serial Monitor
    delay(100);                      // wait 0.1 s
    return;                          // skip the rest of loop() and start again from the top
  }

  // MOUSE ON
  // we only get here if pin 7 is HIGH (jumper on 3.3V)
  digitalWrite(13, HIGH);            // LED on = mouse is ON
  Serial.println("Mouse ON");

  //  TEST MOVEMENT 
  // move the cursor 5 pixels, then flip the direction for next time
  // so the cursor shakes right, left, right, left etc
  Mouse.move(5 * direction, 0, 0);   // (x, y, scroll) -> only x changes
  direction = -direction;            // +1 becomes -1, -1 becomes +1
  delay(200);                        // wait 0.2 s so the movement is easy to see
}