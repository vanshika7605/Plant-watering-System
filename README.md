# 🌱 Autonomous Plant Watering Rover

A DIY 4-wheel rover built on an Arduino platform that carries a water tank and pump to water a plant automatically, based on real-time soil moisture readings.

![Plant Watering Rover](images/robot-photo.jpg)

## 📖 Overview

This project combines a manually-driven RC-style car chassis with an automatic watering system. The rover carries a water tank (a repurposed plastic bottle), a mini water pump, and a soil-moisture-sensing arm. Movement and the sensor arm are controlled manually via DPDT switches wired directly to the battery, while an Arduino monitors soil moisture and automatically triggers the pump through a relay to water the plant when it needs it.

## ✨ Features

- 🚗 Manually driven 4-wheel rover chassis (DC motors + DPDT switches)
- 💧 Automatic watering based on live soil moisture readings
- 🔋 Fully portable — powered by a LiPo battery
- 🪴 Simple hysteresis-based control logic to avoid the pump rapidly cycling on/off
- 🧪 Easy-to-calibrate moisture thresholds

## 🛠️ How It Works

1. The rover is manually driven near the plant using the DPDT switches, which directly control the drive motors from the LiPo battery.
2. A separate motor (also directly switch-controlled, no motor driver used) lowers the soil moisture sensor arm into the pot.
3. The Arduino continuously reads the analog soil moisture sensor.
4. If the moisture level drops **below 30%**, the Arduino energizes a relay, which switches the water pump **ON**.
5. Water is drawn from the bottle tank and delivered through tubing into the pot.
6. Once the moisture level rises **above 70%**, the Arduino switches the pump **OFF** again.
7. Between 30–70%, the pump simply holds its last state, which prevents rapid on/off "flickering" right at the threshold.

## 🔩 Components Used

| Component | Purpose |
|---|---|
| Arduino Uno/Nano | Main controller — reads sensor, controls the pump relay |
| DC motors (x2 or x4) | Drive the rover's wheels |
| DPDT switches | Manual forward/reverse control of the drive motors |
| LiPo battery | Powers the whole rover |
| Breadboard | Prototyping the sensor + relay circuit |
| Jumper wires | Connecting Arduino, sensor, and relay |
| Soil moisture sensor (analog) | Detects how dry/wet the soil is |
| Relay module (1-channel) | Switches the water pump on/off under Arduino control |
| Mini water pump | Pumps water from the tank to the plant |
| Plastic bottle (tank) | Water reservoir |
| Silicone/plastic tubing | Carries water from pump to plant pot |
| Wheels + chassis | Rover base/frame |
| Power switch | Main on/off for the electronics |
| Battery connector | Connects LiPo battery to the circuit |
| Screws / standoffs | Mounting hardware |

> **Note:** No motor driver module (e.g. L298N) is used in this build — all motors, including the sensor-arm motor, are switched directly via the DPDT switches from the battery. Only the water pump is controlled electronically, via the Arduino + relay.

## ⚡ Circuit Notes

- **Soil moisture sensor** → Analog pin `A0` on the Arduino
- **Relay module (IN pin)** → Digital pin `D7` on the Arduino
- **Relay module (COM/NO)** → Wired in series with the water pump's power line
- **Drive motors & sensor-arm motor** → Wired directly to the LiPo battery through DPDT switches (no Arduino/driver involvement)

Since sensors vary between units, calibrate the `DRY_RAW` and `WET_RAW` values in the sketch by:
1. Uploading the code and opening the Serial Monitor
2. Noting the raw reading with the sensor in dry air (this becomes `DRY_RAW`)
3. Noting the raw reading with the sensor tip in a cup of water (this becomes `WET_RAW`)

## 💻 Code

The Arduino sketch is in [`code/watering_bot.ino`](code/watering_bot.ino).

Key logic:
```cpp
if (moisturePercent < MOISTURE_LOW) {
    setPump(true);   // soil too dry -> start watering
} else if (moisturePercent > MOISTURE_HIGH) {
    setPump(false);  // soil wet enough -> stop watering
}
```

## 🚀 Getting Started

1. Wire up the soil moisture sensor and relay module as described above.
2. Open `code/watering_bot.ino` in the Arduino IDE.
3. Calibrate `DRY_RAW` and `WET_RAW` for your sensor (see Circuit Notes above).
4. Upload the sketch to your Arduino.
5. Fill the bottle tank with water, position the rover near your plant, and lower the sensor arm into the soil.
6. Watch it water automatically as the soil dries out!

## 🔮 Future Improvements

- Add a motor driver (e.g. L298N) for smoother, code-controlled rover movement
- Add Bluetooth/Wi-Fi (HC-05 / ESP8266) for remote control and monitoring
- Add a water-level sensor in the tank to avoid running the pump dry
- Log moisture data over time to track plant health

## 📄 License

This project is open-source under the [MIT License](LICENSE).
=======
# Plant-watering-System
🌱 “An Arduino-based automatic plant watering system using a soil moisture sensor and water pump.”
