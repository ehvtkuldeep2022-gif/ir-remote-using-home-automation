#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

const uint16_t RECV_PIN = 15;   // IR receiver pin
const int relayPin = 12;        // Relay control pin

IRrecv irrecv(RECV_PIN);
decode_results results;

// 👉 Yahan apna HEX code daalo (Serial Monitor se jo mile)
uint32_t targetCode = 0xFFA25D;   // example code

bool relayState = false;

void setup() {
  Serial.begin(115200);

  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW); // relay OFF start

  irrecv.enableIRIn(); // start IR receiver

  Serial.println("ESP32 IR Relay System Ready...");
}

void loop() {

  if (irrecv.decode(&results)) {

    uint32_t irCode = results.value;

    Serial.print("Received HEX: 0x");
    Serial.println(irCode, HEX);

    // Ignore invalid codes (VERY IMPORTANT fix)
    if (irCode == 0xFFFFFFFF) {
      irrecv.resume();
      return;
    }

    // Toggle relay on correct button
    if (irCode == targetCode) {

      relayState = !relayState;

      digitalWrite(relayPin, relayState ? HIGH : LOW);

      Serial.println(relayState ? "Relay ON" : "Relay OFF");
    }

    irrecv.resume(); // next signal ready
  }
}