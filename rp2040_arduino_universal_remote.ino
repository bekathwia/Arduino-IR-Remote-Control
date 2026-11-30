/*
  UNIVERSAL "NEVER-LOST" REMOTE — RP2040 version
  ------------------------------------------------
  Five buttons, five jobs:
    1. TV power
    2. Receiver power
    3. Receiver volume up
    4. Receiver volume down
    5. Receiver mute

  BEFORE UPLOADING:
  Run rp2040_1_ir_code_capture.ino first, capture each button's
  protocol / address / command / bit count, and fill in the
  CHANGE ME section below.

  HARDWARE:
    - IR LED (through a current-limiting resistor, or a transistor
      driver circuit for more range) -> GP4 (IR_SEND_PIN)
    - 5 momentary push buttons, each wired between the listed GPIO and GND
      (uses internal pullups — no external resistors needed)
    - Optional: status LED on GP25 (the Pico's onboard LED)

  LIBRARY NEEDED:
    - "IRremote" by Armin Joachimsmeyer
*/

#define IR_SEND_PIN 16

#include <IRremote.hpp>

// ---------- PINS ----------
const uint8_t BTN_TV_POWER  = 15;
const uint8_t BTN_RCV_POWER = 14;
const uint8_t BTN_VOL_UP    = 12;
const uint8_t BTN_VOL_DOWN  = 11;
const uint8_t BTN_MUTE      = 13;
const uint8_t STATUS_LED    = 17; // Pico onboard LED; use a separate LED+resistor on other boards

// ---------- CHANGE ME: paste your captured values here ----------
// { protocol, address, command, numberOfBits }
// Example for a typical NEC TV: { NEC, 0x04, 0x08, 32 }
// Protocol names available: NEC, SONY, SAMSUNG, LG, PANASONIC, RC5, RC6, etc.

// IRData tvPowerCode      = { NEC, 0x4, 0x8, 0 }; // <-- replace
// IRData receiverPowerCode = { NEC, 0x7E, 0x2A, 0  }; // <-- replace
// IRData volumeUpCode     = { NEC, 0x7A, 0x1A, 0 }; // <-- replace
// IRData volumeDownCode   = { NEC, 0x7A, 0x1B, 0 }; // <-- replace
// IRData muteCode         = { NEC, 0x7A, 0x1C, 0 }; // <-- replace
// ------------------------------------------------------------------

struct Button {
  uint8_t pin;
  //IRData* code;
  bool wasPressed;
};

// Button buttons[] = {
//   {BTN_TV_POWER,  &tvPowerCode,       false},
//   {BTN_RCV_POWER, &receiverPowerCode, false},
//   {BTN_VOL_UP,    &volumeUpCode,      false},
//   {BTN_VOL_DOWN,  &volumeDownCode,    false},
//   {BTN_MUTE,      &muteCode,          false},
// };

Button buttons[] = {
  {BTN_TV_POWER,        false},
  {BTN_RCV_POWER, false},
  {BTN_VOL_UP,      false},
  {BTN_VOL_DOWN,    false},
  {BTN_MUTE,          false},
};
const uint8_t NUM_BUTTONS = sizeof(buttons) / sizeof(buttons[0]);

void setup() {
  Serial.begin(115200);
  IrSender.begin(IR_SEND_PIN);

  pinMode(STATUS_LED, OUTPUT);
  for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
    pinMode(buttons[i].pin, INPUT_PULLUP);
  }

  Serial.println("Remote ready.");
}

void loop() {
  for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
    bool isPressed = (digitalRead(buttons[i].pin) == LOW); // pressed = pulled to GND

    if (isPressed && !buttons[i].wasPressed) {
      flashStatusLed();
      
      //IrSender.write(buttons[i].code);
      switch (i){
        case 0:
        Serial.println("Button pressed: TV power");
        IrSender.sendNEC(0x4, 0x8, 1);
        break;
      case 1:
        Serial.println("Button pressed: Reciever power");
        IrSender.sendNEC(0x7E, 0x2A, 1);
        break;
      case 2:
        Serial.println("Button pressed: Receiver volume up");
        IrSender.sendNEC(0x7A, 0x1A, 1);
        break;
      case 3:
        Serial.println("Button pressed: Receiver volume down");
        IrSender.sendNEC(0x7A, 0x1B, 1);
        break;
      case 4:
        Serial.println("Button pressed: Receiver mute");
        IrSender.sendNEC(0x7A, 0x1C, 1);
        break;

    }
    }
    buttons[i].wasPressed = isPressed;
  }
  delay(20); // basic debounce interval
}

void flashStatusLed() {
  digitalWrite(STATUS_LED, HIGH);
  delay(30);
  digitalWrite(STATUS_LED, LOW);
}
