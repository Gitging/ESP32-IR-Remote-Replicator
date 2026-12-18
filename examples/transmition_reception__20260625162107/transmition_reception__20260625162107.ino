#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

const uint16_t RECV_PIN = 15;

IRrecv irrecv(RECV_PIN);
decode_results results;

void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn();

  Serial.println();
  Serial.println("================================");
  Serial.println("ESP32 IR Remote Decoder");
  Serial.println("Point your remote and press a button.");
  Serial.println("================================");
}

void loop() {

  if (irrecv.decode(&results)) {

    Serial.println("--------------------------------");

    Serial.print("Protocol : ");
    Serial.println(typeToString(results.decode_type));

    Serial.print("Hex Code : ");
    Serial.println(resultToHexidecimal(&results));

    Serial.print("Bits     : ");
    Serial.println(results.bits);

    Serial.print("Raw Value: 0x");
    Serial.println(results.value, HEX);

    irrecv.resume();
  }
}