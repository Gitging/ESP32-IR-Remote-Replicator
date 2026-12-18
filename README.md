# ESP32 IR Remote Replicator

A solo embedded systems project exploring infrared remote control communication using an ESP32, IR receiver and IR emitter.

## Features
- Receive and identify supported infrared communication protocols.
- Display decoded hexadecimal data, bit counts and source-code representations in the serial monitor.
- Reproduce supported fixed-code consumer IR commands for compatible household appliances.
- Explore IR communication used by TVs, air conditioners and compatible lights.

## How it works
```mermaid
flowchart LR
    A[Household remote] -->|Infrared pulses| B[IR receiver]
    B --> C[ESP32 / protocol decoder]
    C --> D[Serial inspection]
    C --> E[IR emitter]
    E -->|Infrared command| F[Compatible appliance]
```

## Hardware
| Component | Example connection |
| --- | --- |
| IR receiver signal | GPIO 15 |
| IR emitter module control | GPIO 17 |
| Ground | Common GND |

Use a 3.3 V-compatible receiver. Use an appropriate current-limited LED driver or transistor circuit for a bare IR LED; do not connect a high-current emitter directly to a GPIO. Check module power and logic levels.

## Usage
1. Install Arduino IDE, ESP32 board support and `IRremoteESP8266` from Library Manager.
2. Open the desired sketch (each sketch is independent).
3. Upload and open Serial Monitor at 115200 baud.
4. Point your own household appliance remote toward the receiver and press a button.
5. Inspect the protocol, message length and decoded data.

The receiver examples preserve the available earlier decoding sketches. The fixed-code replay sketch supports selected consumer protocols and requires an explicit serial command to transmit. Long or stateful AC protocols often need appliance-specific handling; compatibility is not universal.

## Scope
This is a solo project for learning consumer IR communication on devices you own or have permission to operate. It is not intended for cars, access controls, alarms, rolling-code or encrypted systems, or RF remotes. IR protocols are communication formats, not necessarily security protocols.

## Verification
Receiver sketches are preserved from project files. The current replay sketch and example wiring need hardware verification.
