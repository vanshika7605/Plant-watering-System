/*
  =====================================================
   Autonomous Plant Watering Rover
  =====================================================
  A DC-motor "rover" chassis carries a water tank + pump
  to a plant. A soil moisture sensor decides when the
  pump should run:

    - If soil moisture is BELOW the "dry" threshold  -> turn pump ON  (start watering)
    - If soil moisture is ABOVE the "wet" threshold   -> turn pump OFF (stop watering)
    - In between the two thresholds -> keep doing whatever it was already doing
      (this hysteresis band stops the pump from rapidly
       switching on/off right at the boundary)

  Movement of the rover and the sensor-arm motor are
  controlled manually via DPDT switches wired directly
  to the LiPo battery (not through this code / no motor
  driver module is used for them). This sketch only
  handles reading the soil sensor and driving the pump
  through a relay.

  ---------------------------------------------------
  Hardware used with this sketch:
    - Arduino Uno/Nano
    - Analog soil moisture sensor  -> A0
    - 1-channel relay module       -> D7  (drives the water pump)
    - Water pump (submersible/mini DC pump) wired through the relay
  ---------------------------------------------------
*/

// ---------- Pin definitions ----------
const int MOISTURE_SENSOR_PIN = A0;   // Analog output of the soil moisture sensor
const int RELAY_PIN           = 7;    // Digital pin controlling the relay -> pump

// ---------- Calibration values ----------
// Raw analog readings (0-1023) from the sensor.
// IMPORTANT: These vary sensor to sensor and soil to soil.
// Calibrate by dipping the sensor in a cup of water (fully wet)
// and holding it in air / dry soil (fully dry), then note the
// raw values from Serial Monitor and adjust below.
const int DRY_RAW = 1023;   // raw reading in completely dry soil/air
const int WET_RAW = 400;    // raw reading in completely wet soil/water

// ---------- Moisture thresholds (in %) ----------
// Water turns ON when moisture drops below MOISTURE_LOW
// Water turns OFF when moisture rises above MOISTURE_HIGH
const int MOISTURE_LOW  = 30;   // % - "dry" threshold, start watering
const int MOISTURE_HIGH = 70;   // % - "wet" threshold, stop watering

// Relay module logic: many cheap relay boards are ACTIVE LOW
// (LOW = relay energized/pump ON). Flip this if yours is active HIGH.
const bool RELAY_ACTIVE_LOW = true;

bool pumpIsOn = false;

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false); // start with pump OFF
}

void loop() {
  int rawValue = analogRead(MOISTURE_SENSOR_PIN);
  int moisturePercent = rawToPercent(rawValue);

  Serial.print("Raw: ");
  Serial.print(rawValue);
  Serial.print("  Moisture: ");
  Serial.print(moisturePercent);
  Serial.println("%");

  if (moisturePercent < MOISTURE_LOW) {
    // Soil is dry -> water the plant
    setPump(true);
  } else if (moisturePercent > MOISTURE_HIGH) {
    // Soil is wet enough -> stop watering
    setPump(false);
  }
  // else: inside the 30-70% band, leave the pump in its current state

  delay(1000); // check once per second
}

// Converts a raw analog reading into an approximate moisture percentage.
int rawToPercent(int raw) {
  int percent = map(raw, DRY_RAW, WET_RAW, 0, 100);
  percent = constrain(percent, 0, 100);
  return percent;
}

// Turns the pump on/off through the relay, respecting active-low/high wiring.
void setPump(bool on) {
  pumpIsOn = on;
  bool pinState = RELAY_ACTIVE_LOW ? !on : on;
  digitalWrite(RELAY_PIN, pinState ? HIGH : LOW);

  Serial.println(on ? "Pump ON" : "Pump OFF");
}
