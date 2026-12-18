// ESP32 household IR remote receiver and fixed-code replay
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRsend.h>
#include <IRutils.h>

constexpr uint16_t RECV_PIN = 15;
constexpr uint16_t SEND_PIN = 17;
IRrecv irrecv(RECV_PIN, 1024, 50, true);
IRsend irsend(SEND_PIN);
decode_results results;
decode_type_t savedProtocol = UNKNOWN;
uint64_t savedValue = 0;
uint16_t savedBits = 0;
bool ready = false;

bool supported(decode_type_t protocol) {
  // Restrict transmission to common fixed-code household IR protocols.
  return protocol == NEC || protocol == SONY || protocol == SAMSUNG ||
         protocol == RC5 || protocol == RC6;
}

void setup() {
  Serial.begin(115200);
  irsend.begin();
  irrecv.enableIRIn();
  Serial.println("Point your own household remote toward the receiver.");
  Serial.println("Type s to send the captured supported command; c to clear.");
}

void loop() {
  if (irrecv.decode(&results)) {
    Serial.println(resultToHumanReadableBasic(&results));
    if (!results.repeat) {
      ready = supported(results.decode_type) && results.bits > 0 && results.bits <= 64;
      if (ready) {
        savedProtocol = results.decode_type;
        savedValue = results.value;
        savedBits = results.bits;
        Serial.println("Captured. Type s to transmit.");
      } else {
        Serial.println("Inspection only: unsupported or non-fixed-code message.");
      }
    }
    irrecv.resume();
  }

  if (Serial.available()) {
    const char command = Serial.read();
    if (command == 'c') {
      ready = false;
      Serial.println("Capture cleared.");
    } else if (command == 's') {
      if (!ready) {
        Serial.println("No supported command captured.");
        return;
      }
      irrecv.disableIRIn();
      const bool ok = irsend.send(savedProtocol, savedValue, savedBits);
      delay(100);
      irrecv.enableIRIn();
      Serial.println(ok ? "Command sent." : "Protocol not enabled for sending.");
    }
  }
  delay(5);
}
