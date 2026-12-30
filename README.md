DashCore — CAN-Based Digital Instrument Cluster
<p align="center">
  <strong>Three LPC2129 Nodes · Embedded C · Classical CAN · 128 × 64 GLCD</strong><br>
  Distributed sensing · Fault-aware communication · Real-time dashboard
</p>
Overview
DashCore is a three-node embedded digital instrument-cluster prototype built using NXP LPC2129 ARM7 microcontrollers. Each node performs a dedicated task and exchanges sensor measurements, warning states and heartbeat messages over a shared 125 kbps Classical CAN network.
The system validates incoming data, monitors node availability and message freshness, distinguishes sensor faults from valid readings, and provides timed CAN bus-off recovery without requiring a complete microcontroller reset.
> \*\*Project status:\*\* DashCore is an educational laboratory prototype, not an automotive-qualified or safety-critical instrument. It must not be used for safety-critical driving decisions.
Highlights
Three independent LPC2129 firmware nodes.
LM35 temperature acquisition using the 10-bit ADC.
Resistive float-type fuel sender measurement with calibration and fixed-point filtering.
Classical CAN communication using standard 11-bit identifiers at 125 kbps.
128 × 64 KS0108-compatible GLCD with a 1 KiB framebuffer.
Pixel, line, rectangle, bar, icon and text drawing functions.
Eight active-low LED indicators.
Heartbeat, rolling-counter, sensor-validity and message-freshness supervision.
CAN bus-off detection and timed recovery service.
Regression tests and a GitHub Actions workflow.
System architecture
The following Mermaid diagram is rendered by GitHub when this README is viewed in the repository.
```mermaid
flowchart TB
    subgraph N1\["NODE 1 — TEMPERATURE ECU"]
        LM\["LM35 temperature sensor"]
        ADC1\["LPC2129 ADC"]
        TPROC\["Temperature conversion<br/>validation and overheat hysteresis"]
        LM --> ADC1 --> TPROC
    end

    subgraph N2\["NODE 2 — FUEL ECU"]
        FUEL\["Resistive fuel sender"]
        ADC2\["LPC2129 ADC"]
        FPROC\["Filtering and calibration<br/>fuel percentage and low-fuel hysteresis"]
        FUEL --> ADC2 --> FPROC
    end

    subgraph BUS\["SHARED CLASSICAL CAN NETWORK — 125 kbps"]
        CAN\["CAN1 bus<br/>11-bit identifiers"]
    end

    subgraph N3\["NODE 3 — DASHBOARD ECU"]
        RX\["CAN receive and validation"]
        SUP\["Heartbeat and stale-data supervision"]
        DISP\["128 × 64 GLCD"]
        LED\["8 active-low LED indicators"]
        RX --> SUP
        SUP --> DISP
        SUP --> LED
    end

    TPROC -->|"0x200 temperature<br/>0x100 warning<br/>0x700 heartbeat"| CAN
    FPROC -->|"0x210 fuel<br/>0x110 warning<br/>0x701 heartbeat"| CAN
    CAN --> RX
    N3 -.->|"0x702 heartbeat"| CAN
```
Node	Responsibility	Main CAN messages
Node 1 — Temperature	Reads and validates LM35 output, converts temperature and applies overheat hysteresis.	Temperature, overheat warning, heartbeat
Node 2 — Fuel	Reads sender voltage, filters ADC samples, calculates fuel percentage and applies low-fuel hysteresis.	Fuel level, low-fuel warning, heartbeat
Node 3 — Dashboard	Receives and validates CAN messages, supervises node health, updates the GLCD and drives alert LEDs.	Dashboard heartbeat
Hardware and development environment
Item	Configuration
Microcontrollers	3 × NXP LPC2129, ARM7TDMI-S
Crystal / CPU / peripheral clock	12 MHz / 60 MHz / 15 MHz
ADC	10-bit, nominal 3.3 V reference
Temperature sensor	LM35, nominal output scale 10 mV/°C
Fuel sensor	Resistive float-arm sender with suitable signal-conditioning divider
CAN	CAN1 with board-level transceiver interfaces
CAN bit rate	125 kbps
Display	KS0108-compatible 128 × 64 monochrome GLCD
Alert panel	Eight active-low LEDs
IDE / compiler	Keil µVision4, ARM compiler
Programming	Flash Magic ISP
Regression tests	GCC and Clang host test harnesses
The firmware configuration uses a 12 MHz crystal, 60 MHz CPU clock and 15 MHz peripheral clock. Verify the actual development-board clock and peripheral configuration before building or wiring hardware.
Hardware connections
Node 1 — Temperature input
LPC2129 signal	Connection
P0.28 / AD0.1	Conditioned LM35 analog output
P0.25 / RD1	CAN1 transceiver receive signal
Dedicated TD1	CAN1 transceiver transmit signal
GND	Common sensor/interface reference
Node 2 — Fuel input
LPC2129 signal	Connection
P0.28 / AD0.1	Fuel sender divider/interface output
P0.25 / RD1	CAN1 transceiver receive signal
Dedicated TD1	CAN1 transceiver transmit signal
GND	Common sensor/interface reference
The fuel sender is treated as a resistive float sender. Its empty/full ADC endpoints depend on the actual sender and divider and must be calibrated. Do not connect an unverified sender output directly to an LPC2129 ADC pin.
Node 3 — GLCD data bus
The current wiring map specified for this project uses a continuous eight-bit data bus:
GLCD signal	LPC2129 pin
D0	P0.0
D1	P0.1
D2	P0.2
D3	P0.3
D4	P0.4
D5	P0.5
D6	P0.6
D7	P0.7
Keep the physical wiring and the GPIO mapping in `glcd.c` consistent. If your checked-out firmware still contains a different mapping, update and verify the driver before powering the GLCD.
Node 3 — GLCD control and LED panel
Signal	LPC2129 pin	Purpose
RS	P0.11	Command/data select
EN	P0.15	Enable pulse
RW	P1.21	Write-only control
CS1	P1.16	Left GLCD controller select
CS2	P1.17	Right GLCD controller select
EN1	Disabled	Optional enable line
LED 1	P0.16	High temperature
LED 2	P0.17	Low fuel
LED 3	P0.18	Node 1 offline
LED 4	P0.19	Node 2 offline
LED 5	P0.20	Temperature sensor fault
LED 6	P0.21	Fuel sensor fault
LED 7	P0.22	Communication fault
LED 8	P0.23	Dashboard alive
The LED outputs are active-low. Use suitable current-limiting resistors and verify the board's LED interface.
CAN physical network
Use a linear CAN bus with a termination resistor at each physical end. The three nodes connect as short stubs to the shared CANH/CANL pair.
```mermaid
flowchart TB
    T1\["120 Ω termination"] --- H1\["CANH trunk"]
    T2\["120 Ω termination"] --- L1\["CANL trunk"]

    H1 --- H2\["CANH"]
    L1 --- L2\["CANL"]

    subgraph N1\["Node 1"]
      X1\["CAN transceiver"]
    end
    subgraph N2\["Node 2"]
      X2\["CAN transceiver"]
    end
    subgraph N3\["Node 3"]
      X3\["CAN transceiver"]
    end

    H2 --- X1
    H2 --- X2
    H2 --- X3
    L2 --- X1
    L2 --- X2
    L2 --- X3
```
Wiring checks
Connect CANH to CANH and CANL to CANL.
Use two 120 Ω termination resistors, one at each physical end.
Do not terminate every node.
Check onboard termination jumpers before adding external resistors.
With power removed, a correctly terminated bus commonly measures about 60 Ω between CANH and CANL.
CANH/CANL connect to the transceiver bus pins, never directly to MCU GPIO pins.
Verify the development-board connector/header pinout; wire colours alone do not establish CAN polarity.
Firmware architecture
Each node is a separate bare-metal firmware project. The code separates hardware drivers from application logic and uses Timer0 as a millisecond time base. The application does not require an RTOS.
Module	Responsibility
`PinFunSet.c`, `defines.h`, `types.h`	Pin multiplexing, bit operations and common types
`Startup.s`, `clock.h`	Startup and clock configuration
`adc.c`, `timer.c`, `delay.c`	ADC acquisition, time base and delays
`can.c`, `can\_defines.h`	CAN transfer, diagnostics, timeout and recovery
`lm35.c`, `fuel.c`	Sensor conversion, filtering and warning hysteresis
`node1.c`, `node2.c`	Sensor-node CAN payload construction
`node3.c`	CAN message decoding and fault supervision
`glcd.c`, `glcd\_graphics.c`	GLCD bus driver and framebuffer drawing
`font.c`, `glcd\_icons.c`, `dashboard.c`	Text, icons and dashboard composition
`alert.c`	Active-low warning and alive LED outputs
Sensor processing
Node 1 — Temperature
The LM35 output is sampled ten times and averaged. ADC timeout, zero and saturation conditions are checked before the result is converted.
Using a nominal 3.3 V ADC reference and 10-bit ADC result:
```text
V\_mV            = ADC\_average × 3300 / 1023
Temperature\_C   = V\_mV / 10
Temperature\_x10 = rounded V\_mV
```
Temperature is represented as a signed 16-bit value in tenths of a degree Celsius. The accepted application range is 0–150.0 °C; `-32768` is reserved for invalid data.
Node 2 — Fuel
The sender voltage is sampled ten times, validated and averaged. A fixed-point low-pass filter smooths changes without floating-point arithmetic.
```text
X      = sum(ADC samples) × 256 / 10
F      = F + (X - F) / 4
Fuel\_% = clamp(100 × (F - Empty × 256) /
               ((Full - Empty) × 256), 0, 100)
```
The archived source defaults are empty = 100, full = 900 and valid ADC range = 80–920. Final hardware calibration must match the actual sender and divider; these constants are not universal sender values.
Warning hysteresis
Warning	Activates	Clears
Overheat	Above 80.0 °C	Below 78.0 °C
Low fuel	Below 15%	Above 18%
Hysteresis helps prevent repeated warning toggling near a threshold.
CAN communication protocol
DashCore uses Classical CAN standard data frames with 11-bit identifiers. It does not use CAN FD or a standardized automotive diagnostic protocol.
CAN bit timing
Parameter	Value
Peripheral clock	15 MHz
Prescaler	10
Sync segment	1 TQ
TSEG1 / TSEG2	8 / 3 TQ
SJW	1 TQ
Total bit time	12 TQ
Sample point	75%
`C1BTR`	`0x00270009`
Bit rate	125,000 bit/s
Message dictionary
CAN ID	Source	DLC	Payload	Nominal period
`0x100`	Node 1	1	Overheat warning: 0/1	On change + 1 s refresh
`0x110`	Node 2	1	Low-fuel warning: 0/1	On change + 1 s refresh
`0x200`	Node 1	3	Temperature LSB, MSB, validity	1 s
`0x210`	Node 2	2	Fuel %, validity	500 ms
`0x700`	Node 1	2	Status, rolling counter	1 s
`0x701`	Node 2	2	Status, rolling counter	1 s
`0x702`	Node 3	2	Status, rolling counter	1 s
Payload conventions
Temperature is signed 16-bit little-endian, in tenths of a degree Celsius.
Measurement validity: `0x01` = valid; `0x02` = sensor fault.
Fuel percentage is in the range 0–100.
Heartbeat byte 0: bit 0 = operational, bit 1 = sensor fault, bit 2 = CAN error.
Heartbeat byte 1 is an 8-bit rolling counter, wrapping modulo 256.
Example payloads:
CAN ID	Bytes	Interpretation
`0x200`	`57 03 01`	85.5 °C, valid
`0x210`	`0C 01`	12% fuel, valid
`0x100`	`01`	Overheat warning active
`0x110`	`01`	Low-fuel warning active
`0x701`	`01 2A`	Node 2 operational, counter 42
These are illustrative payloads, not captured bus traces.
Dashboard and fault supervision
The GLCD is 128 × 64 pixels, arranged as eight pages of eight vertical pixels. Its framebuffer occupies 1,024 bytes. The graphics engine supports pixels, lines, rectangles, filled bars, bitmap icons, text and inversion. Dirty-page column ranges and cached dashboard regions reduce unnecessary display writes.
Task	Configured interval
Temperature acquisition/publication	1,000 ms
Fuel acquisition/publication	500 ms
Heartbeat from each node	1,000 ms
Dashboard refresh	200 ms
Alive LED toggle	500 ms
Alternating warning text	1,000 ms
Startup grace period	3,000 ms
Heartbeat/measurement/counter/warning expiry	Age > 3,000 ms
Node 3 validates CAN identifiers, DLC values, payload ranges and status flags. It tracks heartbeat, measurement, warning and rolling-counter freshness independently. A stale measurement is not displayed as a current valid reading.
LED warning panel
LED	Meaning
L1	High temperature
L2	Low fuel
L3	Node 1 offline
L4	Node 2 offline
L5	Temperature sensor fault
L6	Fuel sensor fault
L7	Communication fault
L8	Dashboard alive
The LEDs are independently controlled so multiple conditions can be visible simultaneously. The GLCD has a single warning line: communication/offline faults take priority, followed by sensor faults and then physical warnings. High temperature and low fuel alternate when both are active.
Dashboard data flow
```mermaid
flowchart TD
    A\["CAN frame received"] --> B{"Known CAN ID?"}
    B -- No --> Z\["Reject frame"]
    B -- Yes --> C{"DLC and payload valid?"}
    C -- No --> Z
    C -- Yes --> D\["Update data and receive timestamp"]
    D --> E\["Check heartbeat and rolling counter"]
    E --> F{"Data fresh and sensor valid?"}
    F -- No --> G\["Show invalid / offline status"]
    F -- Yes --> H\["Update temperature or fuel display"]
    G --> I\["Update warning LEDs and GLCD"]
    H --> I
```
CAN diagnostics and recovery
The firmware monitors CAN controller status and exposes debugger-visible diagnostics, including:
`canGlobalStatus`
`canTxErrorCount` and `canRxErrorCount`
`canBusOff` and `canErrorState`
`canRecoveryState`
`canBusOffCount`
`canRecoveryCount`
`canTxTimeoutCount`
`CAN\_Service()` runs in the foreground. It detects bus-off, waits through a timed holdoff, releases reset mode and allows hardware bus-free synchronization. It does not force-clear error counters to bypass recovery. Application-level recovery is confirmed only after fresh messages and heartbeat supervision resume.
Repository structure
```text
DashCore/
├── README.md
├── CHANGELOG.md
├── DashCore\_Firmware/
│   ├── NODE1/                 # Temperature firmware
│   ├── NODE2/                 # Fuel firmware
│   └── NODE3/                 # Dashboard firmware
├── diagnostics/               # Standalone development experiments
├── tests/                     # Host tests and ARM compilation checks
├── docs/                      # Supporting technical documentation
├── assets/
│   └── evidence/              # Prototype photographs
└── .github/
    └── workflows/             # Automated software checks
```
Build and program
Requirements
Keil µVision4 with ARM compiler and LPC2129 device support.
Three compatible LPC2129 development boards.
Suitable power supplies and CAN transceiver interfaces.
LM35 sensor and resistive fuel sender with suitable signal conditioning.
KS0108-compatible 128 × 64 GLCD and LED panel.
Flash Magic or another supported LPC2129 ISP programming interface.
Build steps
Clone the repository:
```bash
   git clone https://github.com/Muppuri-Chandu/DashCore.git
   cd DashCore
   ```
Open the three production Keil projects separately:
`Node1\_temp.uvproj`
`Node2\_Fuel.uvproj`
`Node3\_Dashboard.uvproj`
Confirm the selected target is LPC2129 and verify the oscillator and clock configuration.
Build each node independently and resolve all compiler/linker errors.
Enable HEX output if required by the programming workflow.
Program each board using Flash Magic/ISP and the board's ISP/reset procedure.
With power disconnected, verify sensor wiring, GLCD pin mapping, CANH/CANL polarity, common ground and bus termination.
Power all three nodes and confirm fresh measurements and heartbeats appear on the dashboard.
Use the vendor LPC21xx device header for production builds. `tests/LPC21xx.h` is a mock header for host tests and must not replace the production device header. Standalone diagnostic experiments may require additional GLCD dependencies.
Verification
The repository includes automated C regression tests and a GitHub Actions workflow.
Run the regression suite on Linux:
```bash
bash tests/run\_tests.sh firmware
```
Run the CAN recovery harness for all three node drivers:
```bash
for node in NODE1 NODE2 NODE3; do
    gcc -I"DashCore\_Firmware/$node" -Itests tests/test\_recovery.c \\
        "DashCore\_Firmware/$node/can.c" \\
        -o "/tmp/dashcore-recovery-$node"
    "/tmp/dashcore-recovery-$node"
done
```
The archived candidate was checked with Clang targeting ARM7TDMI and GCC host test harnesses. The repository documents passing checks for sensor conversion, warning hysteresis, cross-node warning combinations, startup/offline handling, stale data, heartbeat encoding and CAN recovery.
Host/mock-register tests do not prove electrical CAN behaviour, measured timing, sensor accuracy or automotive qualification.
Troubleshooting
Symptom	Checks
GLCD blank	Check power, contrast, reset, controller compatibility, chip-select wiring and data-bus mapping.
GLCD text/graphics corrupted	Verify D0–D7 order, GPIO mapping, chip-select polarity and column-64 controller boundary.
CAN nodes remain offline	Check CANH/CANL polarity, transceiver supply, common ground, 125 kbps timing and two-end termination.
Temperature reading incorrect	Check LM35 variant, supply, output, ADC input, reference and calibration.
Fuel percentage incorrect	Measure sender/divider values at empty and full; update calibrated ADC endpoints.
LED indication inverted	Confirm active-low wiring and the LED interface.
CAN bus-off repeats	Inspect wiring shorts, termination, transceiver compatibility, bit timing and disconnected nodes.
Safety and design boundaries
DashCore is an educational prototype, not an automotive-qualified instrument.
Do not use it for safety-critical driving decisions.
Never apply 5 V or 12 V directly to an LPC2129 ADC or GPIO pin.
Verify the exact sensor, transceiver and GLCD module specifications before connecting hardware.
Use suitable signal conditioning, current limiting and driver circuits.
Test the fuel sender in a dry laboratory setup, away from fuel vapour and ignition sources.
Disconnect power before changing wiring or bus termination.
The project does not claim automotive functional-safety, EMC, production diagnostics or vehicle-grade power qualification.
Future improvements
Nonlinear fuel-volume calibration for tank geometry.
Additional speed/RPM acquisition nodes.
Diagnostic event logging.
Configurable thresholds stored in nonvolatile memory.
Stronger cross-frame measurement consistency.
Automotive-grade electrical protection and interfaces.
Documentation
Additional technical material is available in the repository:
`docs/` — hardware, protocol and fault-management documentation.
`diagnostics/` — standalone experiments.
`tests/` — regression and recovery test harnesses.
`CHANGELOG.md` — project change history.
Acknowledgements and license
Developed as a practical embedded-systems engineering project using LPC2129 development boards, Keil tools and laboratory resources. Consult the NXP LPC21xx user manual and the datasheets for the LM35, fuel sender and GLCD module for electrical and register-level requirements.
No open-source license is currently specified in the repository. Do not assume that the project may be redistributed or reused without permission from the copyright holder and any applicable third-party rights holders.
---
<p align="center">
  <strong>DASHCORE</strong><br>
  <em>From sensor acquisition to fault-aware distributed instrumentation.</em>
</p>
