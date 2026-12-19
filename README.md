# Holiday LED Controller

A custom Arduino Nano controller for warm-white Christmas lights, built using LED strings, transistors and hand-soldered connections. It combines two independent PWM channels with automatic nighttime operation and seven lighting effects.

<p align="center">
  <img src="assets/demo.gif" alt="Long LED string in operation" width="265">
  <img src="assets/reindeer-demo.gif" alt="Reindeer lights in operation" width="265">
</p>

## Features

- Two independently controlled PWM channels
- Seven lighting effects and an automatic sequence mode
- Automatic activation at dusk with an eight-hour operating cycle
- Daylight detection to rearm the controller for the next night
- Single-button mode selection
- Non-blocking timing using `millis()`

## Hardware

The lighting is arranged on two sides, each using both control channels:

| Arrangement | LED strings |
| --- | --- |
| Side 1 | 2 × 5 m warm-white strands |
| Side 2 | Approximately 2 m + 1 m, with transparent reindeer decorations in the centre |

### Components

- Arduino Nano
- 2 × 13003X NPN transistors
- 2 × base resistors 500 Ohm
- LDR and voltage-divider resistor
- Momentary push button
- Warm-white LED strings and reindeer decorations
- Regulated low-voltage DC supply, wire and heat-shrink tubing

| Arduino pin | Function |
| --- | --- |
| D3 | Channel A PWM |
| D5 | Channel B PWM |
| D2 | Mode button (active LOW) |
| A0 | LDR input |
| GND | Common ground |


![Circuit schematic](assets/circuit-schematic.png)


Each PWM output drives a transistor through a base resistor. The transistors switch the negative returns of the LED groups, allowing them to alternate or fade independently without addressable LEDs.


<p align="center">
  <img src="assets/controller-wiring.webp" alt="Hand-wired Arduino Nano with both transistor switching stages" width="350">
</p>

## Construction

### 1. Preparing the lights

The original battery-operated reindeer lights were tested alongside the standard LED strings. The strands were arranged into two lighting groups on each side so they could operate independently.

<p align="center">
  <img src="assets/reindeer-original.webp" alt="Original battery-powered reindeer lights" width="255">
  <img src="assets/led-layout-test.webp" alt="Testing the strings and reindeer together" width="255">
</p>

### 2. Building the controller

Two recovered 13003X transistors were connected to the Nano as low-side switches. The controller was assembled by hand without a custom PCB.

<p align="center">
  <img src="assets/13003x-transistor.webp" alt="Recovered 13003X transistor" width="200">
  <img src="assets/controller-assembly.webp" alt="Assembling the Arduino controller" width="255">
</p>

### 3. Wiring and insulation

The thin LED wires were soldered and individually insulated using heat-shrink tubing. Disconnect power while soldering, verify polarity, and check for short circuits before testing.

<p align="center">
  <img src="assets/soldering.webp" alt="Soldering LED wires" width="255">
  <img src="assets/heat-shrink.webp" alt="Insulating the soldered connections" width="255">
</p>


## Firmware

The [Arduino sketch](holiday_led_controller.ino) uses PWM values from 0–255 and non-blocking timing to control brightness and transitions.

### Lighting modes

| Mode | Effect | Timing |
| ---: | --- | --- |
| 0 | Automatic sequence | Changes effect every 14 s |
| 1 | Slow alternating | 550 ms |
| 2 | Double flash | 160 ms per step |
| 3 | Crossfade | PWM step of 4 every 22 ms |
| 4 | Fast alternating | 270 ms |
| 5 | Faster crossfade | PWM step of 5 every 25 ms |
| 6 | Alternating with overlap | 260 ms |
| 7 | Steady on | Both channels at 100% |

Press the button during operation to cycle through the modes.

### Automatic operation

1. Start immediately if already dark at power-on; otherwise, wait for darkness for 2.5 seconds.
2. Activate the lights in automatic mode and run for eight hours.
3. Switch both channels off.
4. Wait for daylight for 2.5 seconds before rearming for the next night.

Default LDR thresholds are 150 for darkness and 700 for daylight. Adjust these for your sensor and installation. The timer is elapsed-time based so it does not use a real-time clock or retain its state after power loss.

## Reproducing the project

1. Check the rated voltage, polarity and current limiting of each LED string. Remove batteries before using an external supply.
2. Assemble the two switching stages and connect the button and LDR according to the diagram.
3. Open the sketch in [Arduino IDE](https://www.arduino.cc/en/software), select Arduino Nano and the correct port and processor, then upload it.
4. Test each channel with a current-limited supply, calibrate the LDR and verify the lighting modes and automatic cycle.
5. Secure and insulate all wiring and fit a suitable enclosure.

## Testing & Validation

The controller was manually tested under different operating conditions,
including normal operation, boundary conditions and unexpected user inputs.

| Test area | Validation performed |
| --- | --- |
| Mode selection | Short, prolonged and repeated button presses |
| Daylight operation | Mode selection and button behaviour while the LEDs are disabled by ambient light |
| Timer operation | The eight-hour operating period was temporarily reduced to 30 seconds to verify automatic shutdown and possible reactivation before daylight |
| LDR threshold | Identification of the threshold between daytime and nighttime conditions |
| Light transitions | Verification of the 2.5-second confirmation delay and behaviour under temporary light changes using a smartphone flashlight |
| Power consumption | Current draw assessment to determine suitable power supply capacity |

The estimated combined LED current was approximately 560 mA,
with additional capacity allowed for the controller and power supply headroom.

### Power and safety

The estimated LED load is around 280 mA per channel (560 mA total), not a recorded measurement. Measure the actual full-load current and allow adequate supply headroom. A 1 A supply may be suitable if its voltage matches the load.

> [!IMPORTANT]
> Verify the component specifications and keep the Nano GPIO current within its 20 mA per-pin specification. Use a suitable driver or logic-level MOSFET if the transistor requires more base current. Preserve LED current limiting and never connect this circuit directly to mains voltage. The exposed controller is not weatherproof.



## References

- [Arduino Nano specifications](https://store.arduino.cc/products/arduino-nano)
- [Arduino PWM output](https://support.arduino.cc/hc/en-us/articles/9350537961500-Use-PWM-output-with-Arduino)

---

Project by Josip Grgić.
