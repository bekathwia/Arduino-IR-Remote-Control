/*
  IR CODE CAPTURE — RP2040 version — run this FIRST
  ---------------------------------------------------
  Point your real TV remote / receiver remote at the IR receiver
  and press each button you care about. The Serial Monitor prints
  the protocol, address, command, and bit count for each press.

  Write down the results for:
    - TV power
    - Receiver power
    - Receiver volume up
    - Receiver volume down
    - Receiver mute

  You'll paste these into 2_universal_remote.ino.

  HARDWARE:
    - IR receiver module (e.g. TSOP38238), OUT -> GP15 (change below if wired elsewhere)
    - VCC -> 3.3V, GND -> GND

  LIBRARY NEEDED (Arduino IDE > Library Manager):
    - "IRremote" by Armin Joachimsmeyer (this is the RP2040-compatible one —
      NOT "IRremoteESP8266", which is ESP-only)

  BOARD PACKAGE:
    - Install "Raspberry Pi Pico/RP2040" by Earle F. Philhower, III
      via Boards Manager, and select your board under Tools > Board.
*/

#define IR_RECEIVE_PIN 3

#include <IRremote.hpp>

void setup() {
  Serial.begin(115200);
  delay(500);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  Serial.println("IR receiver ready. Point a remote at it and press a button...");
}

void loop() {
  if (IrReceiver.decode()) {
    Serial.println("----------------------------------------");
    IrReceiver.printIRResultShort(&Serial);

    Serial.print("Protocol   : ");
    Serial.println(getProtocolString(IrReceiver.decodedIRData.protocol));
    Serial.print("Address    : 0x");
    Serial.println(IrReceiver.decodedIRData.address, HEX);
    Serial.print("Command    : 0x");
    Serial.println(IrReceiver.decodedIRData.command, HEX);
    Serial.print("Bits       : ");
    Serial.println(IrReceiver.decodedIRData.numberOfBits);

    if (IrReceiver.decodedIRData.protocol == UNKNOWN) {
      Serial.println("Protocol not recognized — this device may need raw capture.");
      Serial.println("Let me know and I'll add a raw-timing capture/send sketch.");
    } else {
      Serial.println("Write down: protocol, address, command, and bit count above.");
      Serial.println("These three values go into an IRData entry in sketch 2.");
    }

    IrReceiver.resume();  // ready for next button press
  }
}
