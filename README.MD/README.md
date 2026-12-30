# DashCore -- CAN-Based Digital Instrument Cluster

A three-node embedded system built around **LPC2129 ARM7
microcontrollers**. DashCore collects temperature and fuel-level
information, sends the measurements over a CAN bus, and displays the
information and warnings on a 128×64 graphical LCD.

> **Project type:** Embedded Systems / ARM7 / CAN Communication\
> **CAN speed:** 125 kbps\
> **Display:** KS0108 128×64 GLCD

------------------------------------------------------------------------

## 1. Project Overview

DashCore is divided into three independent nodes:

-   **Node 1 -- Temperature Node:** Reads the LM35 temperature sensor
    through the ADC, processes the reading, detects over-temperature
    conditions, and transmits temperature and warning information.
-   **Node 2 -- Fuel Node:** Reads the fuel-level sensor through the
    ADC, processes the reading, detects low-fuel conditions, and
    transmits fuel and warning information.
-   **Node 3 -- Dashboard Node:** Receives CAN messages, monitors node
    communication and sensor status, updates the GLCD, and controls the
    warning LEDs.

The nodes exchange information through a shared CAN bus.

## 2. System Architecture

``` mermaid
flowchart LR
    A["Node 1<br/>LPC2129<br/>LM35 + ADC"] -->|CAN messages| C["CAN Bus<br/>125 kbps"]
    B["Node 2<br/>LPC2129<br/>Fuel Sensor + ADC"] -->|CAN messages| C
    C -->|CAN messages| D["Node 3<br/>LPC2129<br/>CAN Receiver"]
    D --> E["128×64 KS0108 GLCD"]
    D --> F["Warning LEDs"]
```

### Node responsibilities

  -----------------------------------------------------------------------
  Node              Input / Interface Main              Output
                                      responsibility    
  ----------------- ----------------- ----------------- -----------------
  Node 1            LM35 temperature  Temperature       CAN temperature
                    sensor and ADC    measurement and   and warning
                                      overheat          messages
                                      detection         

  Node 2            Fuel-level sensor Fuel measurement  CAN fuel and
                    and ADC           and low-fuel      warning messages
                                      detection         

  Node 3            CAN bus           Receive, decode,  GLCD information
                                      supervise and     and LED alerts
                                      display data      
  -----------------------------------------------------------------------

## 3. Hardware Requirements

  ------------------------------------------------------------------------
  Component                                 Quantity Purpose
  --------------------- ---------------------------- ---------------------
  LPC2129 ARM7                                     3 Controller for each
  microcontroller                                    node

  LM35 temperature                                 1 Temperature sensing
  sensor                                             

  Fuel-level sensor                                1 Fuel-level sensing

  MCP2551 CAN            As required by the hardware CAN physical-layer
  transceiver                                 design interface

  KS0108 128×64 GLCD                               1 Dashboard display

  LEDs                                             8 Status and warning
                                                     indications

  120 Ω termination                                2 CAN bus termination
  resistors                                          

  Power supply and                       As required Power and
  connecting wires                                   interconnection
  ------------------------------------------------------------------------

**Wiring note:** Use a linear CAN bus and place the two 120 Ω
termination resistors at the physical ends of the bus. Connect the nodes
to a common ground. Verify the voltage levels and pin connections
against the actual boards and transceiver circuit before powering the
system.

## 4. CAN Communication

The CAN bus is configured for **125 kbps**. The following message
identifiers and payload formats describe the project communication map.

### CAN message map

  CAN ID    Transmitting node   Message                     DLC
  --------- ------------------- ------------------------- -----
  `0x100`   Node 1              Overheat warning              1
  `0x110`   Node 2              Low-fuel warning              1
  `0x200`   Node 1              Temperature measurement       3
  `0x210`   Node 2              Fuel measurement              2
  `0x700`   Node 1              Heartbeat                     2
  `0x701`   Node 2              Heartbeat                     2
  `0x702`   Node 3              Heartbeat                     2

### Temperature message -- CAN ID `0x200`

  Byte     Meaning
  -------- ----------------------------
  Byte 0   Temperature low byte
  Byte 1   Temperature high byte
  Byte 2   Measurement validity flags

The temperature value is represented as a signed value multiplied by 10.
For example, **25.0 °C** is represented as **250** before being split
into the low and high bytes.

### Fuel message -- CAN ID `0x210`

  Byte     Meaning
  -------- ----------------------------
  Byte 0   Fuel percentage
  Byte 1   Measurement validity flags

### Warning messages

  CAN ID      Byte 0 value Meaning
  --------- -------------- ----------------------
  `0x100`              `1` Overheat warning ON
  `0x100`              `0` Overheat warning OFF
  `0x110`              `1` Low-fuel warning ON
  `0x110`              `0` Low-fuel warning OFF

### Heartbeat messages

Each node periodically sends a heartbeat to indicate that it is active.

  CAN ID    Node
  --------- --------
  `0x700`   Node 1
  `0x701`   Node 2
  `0x702`   Node 3

## 5. Warning Logic

Hysteresis is used for the temperature and fuel warnings to avoid rapid
ON/OFF switching near a threshold.

  Warning    Turns ON                  Turns OFF
  ---------- ------------------------- -------------------------
  Overheat   Temperature above 80 °C   Temperature below 78 °C
  Low fuel   Fuel below 15%            Fuel above 18%

## 6. Node 3 Dashboard and LED Indications

Node 3 receives the CAN messages and updates the dashboard. Its GLCD
graphics code uses a software framebuffer and dirty-region tracking so
that only changed display areas need to be refreshed.

### LED mapping

The LED outputs are **active LOW**:

-   `LOW` = LED ON
-   `HIGH` = LED OFF

  GPIO pin   Indication
  ---------- --------------------------
  `P0.16`    Overheat
  `P0.17`    Low fuel
  `P0.18`    Node 1 offline
  `P0.19`    Node 2 offline
  `P0.20`    Temperature sensor fault
  `P0.21`    Fuel sensor fault
  `P0.22`    Communication fault
  `P0.23`    Alive indicator

### Node 3 software flow

``` mermaid
flowchart TD
    A["System initialization"] --> B["Initialize timer, alert LEDs, GLCD, CAN and supervision"]
    B --> C["Main loop"]
    C --> D["Service CAN controller"]
    D --> E["Process received CAN frames"]
    E --> F["Read system timer"]
    F --> G["Process supervision and heartbeat"]
    G --> H["Update alert LEDs"]
    H --> I["Update dashboard"]
    I --> C
```

The Node 3 main loop calls the CAN service and processing functions,
reads the timer, processes supervision and heartbeat status, updates
alerts, and refreshes the dashboard.

## 7. Timing and Supervision

  Function                                  Period / Timeout
  --------------------------------------- ------------------
  Node 1 temperature sampling                        1000 ms
  Node 2 fuel sampling and transmission               500 ms
  Node 2 low-fuel status                             1000 ms
  Heartbeat transmission                             1000 ms
  Node 3 heartbeat timeout                           3000 ms
  Node 3 measurement timeout                         3000 ms
  Node 3 warning timeout                             3000 ms
  Node 3 counter timeout                             3000 ms
  Node 3 startup grace period                        3000 ms

The dashboard update interval is controlled by the `DASHBOARD_PERIOD`
macro in the project source.

## 8. GLCD Graphics

The GLCD graphics implementation maintains a software framebuffer named
`GLCD_Buffer`. It tracks modified column ranges for each display page.
When the display is refreshed, the update routine writes the dirty
ranges to the GLCD rather than refreshing every pixel unconditionally.

The graphics functions include:

-   Clear and update the framebuffer.
-   Set and clear individual pixels.
-   Draw horizontal and vertical lines.
-   Draw rectangle outlines and filled rectangles.
-   Draw bitmap images.
-   Clear or invert a display region.
-   Draw characters and strings using font data.

## 9. Project Software Structure

The following is a **logical grouping**, not a claim that every filename
below exists in the repository. Keep the actual filenames and folders
from your source project when uploading it.

  -----------------------------------------------------------------------
  Software area                       Responsibility
  ----------------------------------- -----------------------------------
  Node 1 firmware                     Temperature acquisition,
                                      processing, warning logic and CAN
                                      transmission

  Node 2 firmware                     Fuel acquisition, processing,
                                      warning logic and CAN transmission

  Node 3 `main.c`                     System initialization and main
                                      processing loop

  Node 3 CAN functions                CAN initialization, reception and
                                      message processing

  Node 3 supervision functions        Heartbeat, measurement and
                                      communication supervision

  `alert.c` / `alert.h`               Alert LED control

  `glcd.c` and GLCD graphics files    GLCD low-level operations and
                                      graphics drawing

  `font.h`                            Character font data/interface

  Header files                        Pin definitions, constants and
                                      declarations
  -----------------------------------------------------------------------

## 10. Build and Run

Build each node firmware using the toolchain and project settings
configured for the LPC2129 board.

1.  Open the relevant node project in the configured embedded
    development environment.
2.  Check the target device, clock configuration, CAN settings and pin
    assignments.
3.  Build the Node 1, Node 2 and Node 3 firmware separately.
4.  Program each LPC2129 board with its corresponding firmware.
5.  Connect the CAN bus, transceivers, termination resistors and common
    ground.
6.  Power the nodes and observe the GLCD and LED indications.

> The exact build commands, compiler settings and flashing procedure
> depend on the toolchain and board setup used in the project.

## 11. Testing Checklist

  -----------------------------------------------------------------------
  Test                                Expected observation
  ----------------------------------- -----------------------------------
  Node 1 sends temperature data       Node 3 receives and displays valid
                                      temperature data

  Temperature crosses the overheat ON Overheat warning is activated
  threshold                           

  Temperature crosses the overheat    Overheat warning is cleared
  OFF threshold                       

  Node 2 sends fuel data              Node 3 receives and displays valid
                                      fuel data

  Fuel crosses the low-fuel ON        Low-fuel warning is activated
  threshold                           

  Fuel crosses the low-fuel OFF       Low-fuel warning is cleared
  threshold                           

  A node heartbeat is no longer       Node 3 supervision can indicate the
  received                            node as offline after the
                                      configured timeout

  Sensor validity indicates a fault   The corresponding sensor-fault
                                      indication can be shown

  CAN communication error is detected Communication-fault handling is
                                      activated
  -----------------------------------------------------------------------

Record actual test results on the hardware; the table above is a test
checklist, not a claim that every test has already passed.

## 12. Applications

-   Embedded CAN communication demonstrations.
-   Multi-controller sensor monitoring.
-   Digital dashboard and instrument-cluster prototypes.
-   Microcontroller-based fault and status monitoring.

## 13. Limitations and Safety

DashCore is an educational embedded-systems prototype. It is **not an
automotive-qualified instrument cluster** and must not be used as a
vehicle safety system. Automotive use would require appropriate
engineering validation, diagnostics, environmental testing,
functional-safety analysis and compliance work.

## 14. Future Improvements

-   Add more sensor inputs and dashboard pages.
-   Add data logging for measurements and warning events.
-   Improve diagnostics and fault reporting.
-   Add further validation of CAN message integrity and timing.
-   Perform systematic hardware and communication stress testing.

------------------------------------------------------------------------

**DashCore -- CAN-Based Digital Instrument Cluster**\
*Three LPC2129 nodes working together over CAN to monitor, communicate
and display vehicle-related parameters.*
