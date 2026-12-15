// Arduino Micro Script
// This controls pin alternation with a filter for noisy input
const uint8_t  STROBE_PIN    = 2;      // input from camera strobe pin
const uint8_t  EVERY_PIN     = 9;      // output: turns on lights every frame
const uint8_t  ALTERNATE_PIN = 10;     // output: turns on lights every other frame
const uint16_t CONFIRM_US    = 40;     // noise gate: must be well under your shortest real LOW or HIGH time
const uint32_t MAX_ON_US     = 2000;   // max on: per-pulse failsafe

volatile bool     alt       = false;
volatile bool     armed     = true;    // true = waiting for a real falling edge
volatile bool     ledOn     = false;
volatile uint32_t onSinceUs = 0;

void onStrobe() {
  bool level = digitalRead(STROBE_PIN);
  delayMicroseconds(CONFIRM_US);
  if (digitalRead(STROBE_PIN) != level) return;      // glitch: level didn't hold

  if (level == LOW) {                                // confirmed falling edge
    if (!armed) return;
    armed = false;
    alt = !alt;
    digitalWrite(EVERY_PIN, HIGH);
    if (alt) digitalWrite(ALTERNATE_PIN, HIGH);
    onSinceUs = micros();
    ledOn = true;
  } else {                                           // confirmed rising edge
    if (armed) return;
    armed = true;
    digitalWrite(EVERY_PIN, LOW);
    digitalWrite(ALTERNATE_PIN, LOW);
    ledOn = false;
  }
}

void setup() {
  pinMode(STROBE_PIN, INPUT_PULLUP);
  pinMode(EVERY_PIN, OUTPUT);
  pinMode(ALTERNATE_PIN, OUTPUT);
  digitalWrite(EVERY_PIN, LOW);
  digitalWrite(ALTERNATE_PIN, LOW);
  attachInterrupt(digitalPinToInterrupt(STROBE_PIN), onStrobe, CHANGE);
}

void loop() {
  noInterrupts(); bool on = ledOn; uint32_t t = onSinceUs; interrupts();
  if (on && (micros() - t) >= MAX_ON_US) {
    noInterrupts();
    digitalWrite(EVERY_PIN, LOW);
    digitalWrite(ALTERNATE_PIN, LOW);
    ledOn = false;
    armed = true;
    interrupts();
  }
}
