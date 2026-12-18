#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

const uint16_t RECV_PIN = 15;

IRrecv irrecv(RECV_PIN);
decode_results results;

void setup() {
  Serial.begin(115200);
  delay(500);

  irrecv.enableIRIn();

  Serial.println();
  Serial.println("=================================");
  Serial.println("      ESP32 IR Protocol Scanner");
  Serial.println("=================================");
  Serial.println("Press any button...");
  Serial.println();
}

void loop() {

  if (irrecv.decode(&results)) {

    Serial.println("--------------------------------");

    Serial.print("Protocol : ");
    Serial.println(typeToString(results.decode_type));

    Serial.print("Bits     : ");
    Serial.println(results.bits);

    Serial.print("Hex Code : ");
    Serial.println(resultToHexidecimal(&results));

    Serial.println();

    Serial.println("Human Readable:");
    Serial.println(resultToHumanReadableBasic(&results));

    Serial.println();

    Serial.println("Source Code:");
    Serial.println(resultToSourceCode(&results));

    Serial.println("--------------------------------");
    Serial.println();

    irrecv.resume();
  }
}