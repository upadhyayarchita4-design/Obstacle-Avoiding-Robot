# Proposed wiring — reconstruction only

![Reference connection diagram](wiring.svg)

This is a logical wiring plan for an Arduino Uno and **V1-compatible L293D motor shield**, not a traced schematic of the original project. A V2 shield uses different connections and libraries.

| Component | Connection |
|---|---|
| Left front / rear motors | M1 / M2 |
| Right front / rear motors | M3 / M4 |
| HC-SR04 VCC / GND | 5V / GND |
| HC-SR04 TRIG / ECHO | A0 / A1, used as digital pins |
| Servo signal | D10 (verify the shield servo header) |
| Servo power | Rated regulated 5V supply, common ground |
| Motor power | Shield external motor-power terminals, rated for motors |

Check the shield manual before selecting or removing its power jumper. Use separate suitable regulated logic and motor supplies if necessary, with common ground per the shield documentation. Never attach an unverified battery to a logic rail. Use a protected battery pack rated for the motors' voltage and combined stall current; rectangular 9V batteries generally cannot provide adequate motor current. Verify the driver's current and heat ratings. Switch power off before wiring. Secure the battery and insulate exposed connections.

A servo may draw enough current to reset the Arduino; provide a regulated supply matched to the servo's requirements. Do not connect competing 5V supplies together. Verify motor polarity at low speed with wheels off the ground and adjust the reversal constants in the sketch.
