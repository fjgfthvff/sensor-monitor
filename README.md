# Sensor Monitor (Arduino Uno)

Reads a sensor every second, stores the last 8 readings in a ring buffer,
and turns on a red LED when the average is above 700. It also sends a data
packet with an XOR checksum over serial. Press the button to see the history.

## Concepts used
Pointers, structures, unions, function pointers, static memory (no malloc),
non-blocking timing with millis(), button debouncing.

## Parts (simulated in Wokwi)
Arduino Uno, potentiometer (as the sensor), push button,
green and red LEDs, two 220 ohm resistors.

## Try it
<img width="237" height="239" alt="image" src="https://github.com/user-attachments/assets/c3ad2c70-e923-4410-90f3-21ede3aef03b" />


[Open in Wokwi](https://wokwi.com/projects/484192461874488321)
