#include <Mouse.h>

const int clickPin = A5;    // click electrode circuit output
const int switchPin = 7;    

int click_currentValue = 0;
float click_Threshold = (0.40/5)*1023;        // threshold 400 mV 
float release_Level = click_Threshold * 0.5;  // below this = muscle relaxed (about 0.23 V)

bool clicked = false;              // true after a click, until the muscle relaxes
unsigned long lastClickTime = 0;   // time of the last click (ms)
unsigned long lowSince = 0;        // when the signal first went below release_Level

const unsigned long MIN_GAP = 700;     // at least 0.7 s between two clicks
const unsigned long RELAX_TIME = 250;  // must stay relaxed for 0.25 s

void setup() {
  pinMode(clickPin, INPUT);
  pinMode(switchPin, INPUT);
  pinMode(13, OUTPUT);   // LED: ON after a click, OFF when ready for the next click
  Serial.begin(9600);
  Mouse.begin();
}

void loop() {
  // read and print signal + threshold (Serial Plotter)
  click_currentValue = analogRead(clickPin);
  Serial.print(click_currentValue);
  Serial.print(',');
  Serial.println(click_Threshold);

  // SAFETY SWITCH: pin 7 LOW = mouse OFF
  if (digitalRead(switchPin) == LOW) {
    digitalWrite(13, LOW);
    delay(100);
    return;
  }

  unsigned long now = millis();   // time since the Arduino started (ms)

  // CLICK: above threshold, not clicked yet, and enough time since last click (since we were gettign double clicks from one contraction)
  if (click_currentValue > click_Threshold && clicked == false
      && now - lastClickTime > MIN_GAP) {
    Mouse.click(MOUSE_LEFT);
    digitalWrite(13, HIGH);
    clicked = true;
    lastClickTime = now;
  }

  // RELEASE: the muscle must stay below release_Level for RELAX_TIME
  if (clicked == true) {
    if (click_currentValue < release_Level) {
      if (lowSince == 0) {
        lowSince = now;                  // signal just went low, start timing
      }
      if (now - lowSince > RELAX_TIME) {
        clicked = false;                 // relaxed long enough, ready for next click
        lowSince = 0;
        digitalWrite(13, LOW);
      }
    } else {
      lowSince = 0;                      // signal went up again same contraction
    }
  }

  delay(10);
}