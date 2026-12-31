<div align="center">

# 🚗 WELCOME TO DASHCORE
### The Intelligence Behind Every Signal!

**CAN-BASED DIGITAL INSTRUMENT CLUSTER**

*Sense It • Communicate It • Display It*

</div>

```mermaid
%%{init: {'theme':'base','themeVariables': {
'background':'#061426',
'primaryColor':'#102e4c',
'primaryTextColor':'#ffffff',
'primaryBorderColor':'#00cfff',
'lineColor':'#ff9d00',
'secondaryColor':'#102e4c',
'tertiaryColor':'#061426',
'fontFamily':'Arial'
}}}%%

flowchart TB

    subgraph HERO["🚗 DASHCORE | THE FUTURE OF VEHICLE MONITORING"]
        direction TB
        W["WELCOME TO DASHCORE"]
        T["CAN-Based Digital Instrument Cluster"]
        S["⚡ The Intelligence Behind Every Signal!"]
        W --- T --- S
    end

    subgraph INPUT["SENSOR TECHNOLOGY"]
        direction LR
        A["🌡️ LM35<br/>Temperature Sensor"]
        B["⛽ Fuel Level<br/>Sensor"]
    end

    subgraph CONTROLLER["ARM7 EMBEDDED CONTROLLERS"]
        direction LR
        N1["NODE 1<br/>🌡️ Temperature<br/>Monitoring"]
        N2["NODE 2<br/>⛽ Fuel<br/>Monitoring"]
    end

    CAN(("🔗 CAN BUS<br/>125 kbps"))

    N3["NODE 3<br/>🧠 Dashboard<br/>& Monitoring"]

    subgraph OUTPUT["DIGITAL INSTRUMENT CLUSTER"]
        direction LR
        LCD["📟 128 × 64 GLCD<br/>Digital Dashboard"]
        LED["🚨 8 LED<br/>Warning Indicators"]
    end

    A --> N1
    B --> N2
    N1 --> CAN
    N2 --> CAN
    CAN --> N3
    N3 --> LCD
    N3 --> LED

    subgraph FEATURES["⚡ DASHCORE CAPABILITIES"]
        direction LR
        F1["REAL-TIME<br/>MONITORING"]
        F2["MULTI-NODE<br/>COMMUNICATION"]
        F3["SMART FAULT<br/>DETECTION"]
        F4["GRAPHICAL<br/>DASHBOARD"]
    end

    HERO ~~~ INPUT
    OUTPUT ~~~ FEATURES

    style HERO fill:#061426,stroke:#00cfff,stroke-width:3px,color:#ffffff
    style INPUT fill:#0b2038,stroke:#00cfff,stroke-width:2px,color:#ffffff
    style CONTROLLER fill:#0b2038,stroke:#00cfff,stroke-width:2px,color:#ffffff
    style OUTPUT fill:#0b2038,stroke:#00cfff,stroke-width:2px,color:#ffffff
    style FEATURES fill:#071b30,stroke:#ff9d00,stroke-width:2px,color:#ffffff

    style W fill:#073763,stroke:#00cfff,stroke-width:3px,color:#ffffff
    style T fill:#102e4c,stroke:#ff9d00,stroke-width:2px,color:#ffffff
    style S fill:#102e4c,stroke:#00cfff,stroke-width:2px,color:#00ffff

    style A fill:#123b5d,stroke:#00cfff,stroke-width:2px,color:#ffffff
    style B fill:#123b5d,stroke:#ff9d00,stroke-width:2px,color:#ffffff

    style N1 fill:#123b5d,stroke:#00cfff,stroke-width:3px,color:#ffffff
    style N2 fill:#123b5d,stroke:#00cfff,stroke-width:3px,color:#ffffff
    style N3 fill:#123b5d,stroke:#00cfff,stroke-width:3px,color:#ffffff

    style CAN fill:#321d0b,stroke:#ff9d00,stroke-width:4px,color:#ffffff

    style LCD fill:#073763,stroke:#00cfff,stroke-width:3px,color:#ffffff
    style LED fill:#32151b,stroke:#ff4545,stroke-width:3px,color:#ffffff

    style F1 fill:#102e4c,stroke:#00cfff,color:#ffffff
    style F2 fill:#102e4c,stroke:#00cfff,color:#ffffff
    style F3 fill:#102e4c,stroke:#ff9d00,color:#ffffff
    style F4 fill:#102e4c,stroke:#00cfff,color:#ffffff

    linkStyle default stroke:#ff9d00,stroke-width:2px
```

<div align="center">

### 🏁 THREE NODES. ONE CONNECTED SYSTEM.

**Sense It | Communicate It | Display It**

Welcome to the world of embedded intelligence! 🚀

</div>

---
## 📌 Project Overview

**DashCore – CAN-Based Digital Instrument Cluster** is a multi-node embedded system developed using ARM7 microcontrollers.

The project uses three independent nodes that communicate through the Controller Area Network (CAN) protocol to monitor vehicle parameters and display the information in real time.

### 🎯 Main Objectives

- Monitor engine temperature using an LM35 temperature sensor.
- Monitor fuel level using a fuel-level sensor.
- Transfer sensor information between nodes using CAN communication.
- Display temperature and fuel readings on a 128×64 graphical LCD.
- Detect communication failures and sensor faults.
- Generate visual alerts for high temperature and low fuel conditions.
- Monitor node health using periodic heartbeat messages.

### ⚙️ System Highlights

- Three-node distributed architecture.
- Real-time sensor monitoring.
- CAN-based communication.
- Graphical dashboard with icons and bar graphs.
- Fault detection and node supervision.
- LED-based warning indication.

---
## System Architecture

```mermaid
graph LR

    N1[Node 1 Temperature Monitoring]
    N2[Node 2 Fuel Monitoring]

    CAN[CAN Bus 125 kbps]

    N3[Node 3 Dashboard Monitoring]

    GLCD[128x64 GLCD]
    LED[8 LED Alert System]

    N1 --> CAN
    N2 --> CAN
    CAN --> N3
    N3 --> GLCD
    N3 --> LED
```
### Node Description

| Node | Function | Responsibilities |
|---|---|---|
| Node 1 | Temperature Monitoring | Reads engine temperature using the LM35 sensor, processes ADC data and transmits temperature information through CAN. |
| Node 2 | Fuel Monitoring | Reads fuel level using the fuel sensor, processes ADC data and transmits fuel information through CAN. |
| Node 3 | Dashboard and Monitoring | Receives CAN messages, monitors node health, updates the GLCD and controls LED alerts. |

### CAN Communication Specifications

| Parameter | Specification |
|---|---|
| Communication Protocol | CAN |
| CAN Type | Classical CAN |
| CAN Identifier | 11-bit Standard Identifier |
| CAN Baud Rate | 125 kbps |
| Microcontroller | LPC2129 ARM7 |
| Number of Nodes | 3 |
| Display | 128 × 64 GLCD |
| Alert System | 8 LEDs |

### Key Features

- Real-time temperature and fuel monitoring.
- CAN-based communication between three nodes.
- Graphical dashboard with icons and bar graphs.
- High-temperature and low-fuel warning indications.
- Node health monitoring using heartbeat messages.
- Communication and sensor fault detection.

---
## 🔧 Hardware Components

DashCore uses the following hardware components to monitor vehicle parameters, communicate between nodes and display real-time information.

### Hardware Requirements

| S.No | Component | Quantity | Purpose |
|---|---|---:|---|
| 1 | LPC2129 ARM7 Microcontroller | 3 | Controls Node 1, Node 2 and Node 3. |
| 2 | LM35 Temperature Sensor | 1 | Measures temperature. |
| 3 | Fuel Level Sensor | 1 | Measures fuel level. |
| 4 | CAN Transceiver | As required | Provides the physical CAN bus interface. |
| 5 | 128 × 64 GLCD | 1 | Displays temperature, fuel and system status. |
| 6 | LEDs | 8 | Indicate system warnings and operating conditions. |
| 7 | Power Supply | As required | Supplies power to the system. |
| 8 | Connecting Wires | As required | Provides electrical connections between components. |

### Hardware Overview

| Node | Hardware Components |
|---|---|
| Node 1 | LPC2129, LM35 sensor and ADC |
| Node 2 | LPC2129, fuel sensor and ADC |
| Node 3 | LPC2129, CAN interface, GLCD and 8 LEDs |

## 📸 Hardware Components Gallery

The following photographs show the hardware components used in the DashCore project.

<table>
  <tr>
    <td align="center">
      <img src="components/kit.jpeg" width="250" alt="Hardware Kit">
      <br><b>Hardware Development Kit</b>
    </td>
    <td align="center">
      <img src="components/lm35.jpeg" width="250" alt="LM35 Sensor">
      <br><b>LM35 Temperature Sensor</b>
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="components/fuelguage.jpeg" width="250" alt="Fuel Gauge">
      <br><b>Fuel Level Sensor</b>
    </td>
    <td align="center">
      <img src="components/glcd.jpeg" width="250" alt="GLCD">
      <br><b>Graphical LCD Display</b>
    </td>
  </tr>
</table>

## 🖥️ Dashboard Output and Test Cases

The following screenshots demonstrate the dashboard output under different operating and fault conditions.

<table>
  <tr>
    <td align="center">
      <img src="test%20cases%20images/normal.jpeg" width="300" alt="Normal condition">
      <br><b>Normal Operation</b>
    </td>
    <td align="center">
      <img src="test%20cases%20images/lowfuel.jpeg" width="300" alt="Low fuel">
      <br><b>Low Fuel Warning</b>
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="test%20cases%20images/high%20temperature%20and%20low%20fuel.jpeg" width="300" alt="High temperature and low fuel">
      <br><b>High Temperature and Low Fuel</b>
    </td>
    <td align="center">
      <img src="test%20cases%20images/sensor%20fault.jpeg" width="300" alt="Sensor fault">
      <br><b>Sensor Fault</b>
    </td>
  </tr>
  <tr>
    <td align="center" colspan="2">
      <img src="test%20cases%20images/node%20offline.jpeg" width="300" alt="Node offline">
      <br><b>Node Offline Condition</b>
    </td>
  </tr>
</table>

### GLCD CAN Board

<p align="center">
  <img src="test%20cases%20images/glcd_canboard.jpeg"
       width="70%"
       alt="GLCD CAN Board">
</p>
## 🎥 Project Demonstration Videos

Watch the following videos to understand the hardware setup and dashboard operation.

1. **Hardware Kit Display:** [Watch Video](videos/kit%20display.mp4)

2. **Dashboard Output Display:** [Watch Video](videos/outputdisplay.mp4)
---
## 💻 Software Requirements and Development Tools

The DashCore project was developed using Embedded C and ARM7 development tools. The following software tools were used for firmware development, simulation, programming and version control.

### Software Requirements

| S.No | Software / Tool | Purpose |
|---|---|---|
| 1 | Keil µVision4 | Writing, compiling and debugging Embedded C programs. |
| 2 | Embedded C | Developing firmware for all three nodes. |
| 3 | Proteus | Circuit simulation and testing. |
| 4 | Flash Magic | Programming the LPC2129 microcontroller. |
| 5 | Git | Source code version control. |
| 6 | GitHub | Hosting source code and project documentation. |

### Development Specifications

| Parameter | Details |
|---|---|
| Programming Language | Embedded C |
| Microcontroller | LPC2129 |
| Processor Architecture | ARM7 |
| Development IDE | Keil µVision4 |
| Communication Protocol | Classical CAN |
| Display Interface | GLCD |
| Sensor Interface | ADC |
| Firmware Architecture | Multi-node distributed system |

### Development Workflow

```mermaid
flowchart TD
    A["Write Embedded C Code"]
    B["Compile Using Keil µVision4"]
    C["Debug and Verify Firmware"]
    D["Program LPC2129 Using Flash Magic"]
    E["Test Hardware and CAN Communication"]
    F["Verify GLCD and LED Outputs"]
    G["Upload Source Code to GitHub"]

    A --> B --> C --> D --> E --> F --> G
```
## 🌡️ Node 1 – Temperature Monitoring Node

Node 1 is responsible for monitoring temperature using an LM35 temperature sensor. It uses the ADC peripheral of the LPC2129 microcontroller to read the analog sensor output, processes the temperature value and transmits the information to Node 3 through CAN communication.

### Hardware Components

| S.No | Component | Purpose |
|---|---|---|
| 1 | LPC2129 ARM7 | Processes temperature sensor data. |
| 2 | LM35 Temperature Sensor | Measures temperature. |
| 3 | ADC | Converts the analog sensor output into digital data. |
| 4 | CAN Interface | Transmits temperature and warning information. |

### Hardware Image

<p align="center">
  <img src="components/lm35.jpeg"
       alt="LM35 Temperature Sensor"
       width="350">
  <br>
  <b>LM35 Temperature Sensor</b>
</p>

### Working Principle

1. The LM35 sensor senses the surrounding temperature.
2. It produces an analog voltage proportional to the temperature.
3. The LPC2129 ADC reads the analog voltage.
4. The temperature value is calculated from the ADC reading.
5. The controller checks whether the temperature exceeds the warning threshold.
6. Temperature information and warning status are transmitted to Node 3 through CAN.
7. Node 3 displays the temperature and generates an alert when required.

### Functional Block Diagram

```mermaid
flowchart TD

    A["LM35 Temperature Sensor"]
    B["Analog Voltage Output"]
    C["LPC2129 ADC"]
    D["Temperature Processing"]

    E["CAN Temperature Message<br/>CAN ID: 0x200"]
    F["Overheat Detection<br/>Threshold Check"]
    G["CAN Warning Message<br/>CAN ID: 0x100"]

    H["CAN Bus<br/>125 kbps"]
    I["Node 3<br/>Dashboard and Monitoring"]

    A --> B
    B --> C
    C --> D

    D --> E
    D --> F
    F --> G

    E --> H
    G --> H

    H --> I

    style A fill:#d5f5e3,stroke:#229954,color:#000
    style B fill:#fcf3cf,stroke:#d4ac0d,color:#000
    style C fill:#d6eaf8,stroke:#2874a6,color:#000
    style D fill:#e8daef,stroke:#884ea0,color:#000
    style E fill:#fadbd8,stroke:#cb4335,color:#000
    style F fill:#fadbd8,stroke:#cb4335,color:#000
    style G fill:#fadbd8,stroke:#cb4335,color:#000
    style H fill:#d6eaf8,stroke:#2874a6,color:#000
    style I fill:#d5f5e3,stroke:#229954,color:#000
```

### CAN Message Details

| Message | CAN Identifier | Purpose |
|---|---:|---|
| Overheat Warning | `0x100` | Transmits overheat warning information. |
| Temperature Data | `0x200` | Transmits temperature information. |
| Heartbeat | `0x700` | Indicates Node 1 communication status. |

### Software Modules

| File | Responsibility |
|---|---|
| `main.c` | Main application entry point. |
| `node1.c` | Temperature monitoring application logic. |
| `adc.c` | ADC initialization and data acquisition. |
| `lm35.c` | LM35 temperature conversion. |
| `can.c` | CAN communication functions. |
| `timer.c` | Timer-related operations. |
| `PinFunSet.c` | Pin function configuration. |
| `delay.c` | Delay operations. |

### Key Features

- LM35-based temperature measurement.
- ADC-based analog data acquisition.
- Temperature processing and monitoring.
- Overheat warning detection.
- CAN-based temperature transmission.
- Periodic heartbeat transmission.
- Sensor fault detection.

---
## ⛽ Node 2 – Fuel Monitoring Node

Node 2 is responsible for monitoring the fuel level using a fuel-level sensor. The LPC2129 microcontroller reads the analog sensor output through its ADC, processes the fuel percentage and transmits the information to Node 3 through CAN communication.

### Hardware Components

| S.No | Component | Purpose |
|---|---|---|
| 1 | LPC2129 ARM7 | Processes fuel sensor data. |
| 2 | Fuel Level Sensor | Measures the fuel level. |
| 3 | ADC | Converts analog sensor output into digital data. |
| 4 | CAN Interface | Transmits fuel information and warning status. |

### Hardware Image

<p align="center">
  <img src="components/fuelguage.jpeg"
       alt="Fuel Level Sensor"
       width="350">
  <br>
  <b>Fuel Level Sensor</b>
</p>

### Working Principle

1. The fuel-level sensor detects the fuel level.
2. It produces an analog voltage corresponding to the fuel level.
3. The LPC2129 ADC reads the analog voltage.
4. The controller processes the ADC reading and calculates the fuel percentage using calibration values.
5. The fuel percentage is checked against the low-fuel threshold.
6. Fuel information and warning status are transmitted to Node 3 through CAN.
7. Node 3 updates the fuel reading and displays a low-fuel warning when required.

### Functional Block Diagram

```mermaid
flowchart TD

    A["Fuel Level Sensor"]
    B["Analog Voltage Output"]
    C["LPC2129 ADC"]
    D["ADC Processing and Filtering"]
    E["Fuel Percentage Calculation"]
    F["CAN Fuel Data Message<br/>CAN ID: 0x210"]
    G["Low Fuel Detection<br/>Threshold Check"]
    H["CAN Low Fuel Warning<br/>CAN ID: 0x110"]
    I["CAN Bus<br/>125 kbps"]
    J["Node 3<br/>Dashboard and Monitoring"]

    A --> B
    B --> C
    C --> D
    D --> E

    E --> F
    E --> G
    G --> H

    F --> I
    H --> I
    I --> J

    style A fill:#d5f5e3,stroke:#229954,color:#000
    style B fill:#fcf3cf,stroke:#d4ac0d,color:#000
    style C fill:#d6eaf8,stroke:#2874a6,color:#000
    style D fill:#e8daef,stroke:#884ea0,color:#000
    style E fill:#e8daef,stroke:#884ea0,color:#000
    style F fill:#fadbd8,stroke:#cb4335,color:#000
    style G fill:#fadbd8,stroke:#cb4335,color:#000
    style H fill:#fadbd8,stroke:#cb4335,color:#000
    style I fill:#d6eaf8,stroke:#2874a6,color:#000
    style J fill:#d5f5e3,stroke:#229954,color:#000
```

### CAN Message Details

| Message | CAN Identifier | Purpose |
|---|---:|---|
| Low Fuel Warning | `0x110` | Transmits low-fuel warning information. |
| Fuel Data | `0x210` | Transmits calculated fuel percentage. |
| Heartbeat | `0x701` | Indicates Node 2 communication status. |

### Software Modules

| File | Responsibility |
|---|---|
| `main.c` | Main application entry point. |
| `node2.c` | Fuel monitoring application logic. |
| `adc.c` | ADC initialization and data acquisition. |
| `fuel.c` | Fuel sensor processing and percentage calculation. |
| `can.c` | CAN communication functions. |
| `timer.c` | Timer-related operations. |
| `PinFunSet.c` | Pin function configuration. |
| `delay.c` | Delay operations. |

### Key Features

- Analog fuel-level measurement.
- ADC-based data acquisition.
- Fuel percentage calculation using calibration values.
- Fuel reading filtering.
- Low-fuel warning detection.
- CAN-based fuel data transmission.
- Periodic heartbeat transmission.
- Fuel sensor fault detection.

---
## 🖥️ Node 3 – Dashboard and Monitoring Node

Node 3 acts as the central monitoring unit of the DashCore project. It receives temperature and fuel information from Node 1 and Node 2 through CAN communication.

The LPC2129 microcontroller processes the received CAN messages, monitors the communication status of both nodes, updates the graphical LCD and controls the LED alert system.

### Hardware Components

| S.No | Component | Purpose |
|---|---|---|
| 1 | LPC2129 ARM7 | Main controller for dashboard and monitoring. |
| 2 | CAN Interface | Receives messages from Node 1 and Node 2. |
| 3 | 128 × 64 GLCD | Displays temperature, fuel and system status. |
| 4 | 8 LEDs | Indicate warnings and system conditions. |
| 5 | Timer | Maintains periodic operations and timeout monitoring. |

### Hardware Images

<p align="center">
  <img src="components/glcd.jpeg"
       alt="GLCD Display"
       width="350">
  <br>
  <b>Graphical LCD Display</b>
</p>

<p align="center">
  <img src="components/kit.jpeg"
       alt="DashCore Hardware Kit"
       width="350">
  <br>
  <b>Hardware Development Kit</b>
</p>

### Working Principle

1. Node 3 receives temperature and fuel messages through the CAN interface.
2. It identifies the received messages using their CAN identifiers.
3. It extracts and processes the received data.
4. It monitors the heartbeat messages from Node 1 and Node 2.
5. It detects communication timeouts and node failures.
6. It updates the temperature and fuel readings on the GLCD.
7. It displays communication status and warning messages.
8. It controls the eight LEDs according to the system conditions.

### Functional Block Diagram

```mermaid
flowchart TD

    A["Node 1<br/>Temperature Data"]
    B["Node 2<br/>Fuel Data"]

    C["CAN Bus<br/>125 kbps"]

    D["Node 3<br/>LPC2129 ARM7"]

    E["CAN Reception"]
    F["Message Decoding"]
    G["Node Supervision<br/>Heartbeat and Timeout"]
    H["Temperature and Fuel Processing"]

    I["Dashboard Update"]
    J["Alert Control"]

    K["128 × 64 GLCD"]
    L["8 LED Alert System"]

    A --> C
    B --> C
    C --> D

    D --> E
    E --> F

    F --> G
    F --> H

    G --> I
    H --> I

    G --> J
    H --> J

    I --> K
    J --> L

    style A fill:#d5f5e3,stroke:#229954,color:#000
    style B fill:#d5f5e3,stroke:#229954,color:#000
    style C fill:#d6eaf8,stroke:#2874a6,color:#000
    style D fill:#e8daef,stroke:#884ea0,color:#000
    style E fill:#d6eaf8,stroke:#2874a6,color:#000
    style F fill:#e8daef,stroke:#884ea0,color:#000
    style G fill:#fcf3cf,stroke:#d4ac0d,color:#000
    style H fill:#fcf3cf,stroke:#d4ac0d,color:#000
    style I fill:#d5f5e3,stroke:#229954,color:#000
    style J fill:#fadbd8,stroke:#cb4335,color:#000
    style K fill:#d6eaf8,stroke:#2874a6,color:#000
    style L fill:#fadbd8,stroke:#cb4335,color:#000
```

### CAN Message Details

| Message | CAN Identifier | Source | Purpose |
|---|---:|---|---|
| Temperature Data | `0x200` | Node 1 | Receives temperature information. |
| Overheat Warning | `0x100` | Node 1 | Receives high-temperature warning. |
| Fuel Data | `0x210` | Node 2 | Receives fuel percentage. |
| Low Fuel Warning | `0x110` | Node 2 | Receives low-fuel warning. |
| Node 1 Heartbeat | `0x700` | Node 1 | Monitors Node 1 communication. |
| Node 2 Heartbeat | `0x701` | Node 2 | Monitors Node 2 communication. |

### Software Modules

| File | Responsibility |
|---|---|
| `main.c` | Main application execution and initialization. |
| `node3.c` | Node 3 application and monitoring logic. |
| `can.c` | CAN reception and communication handling. |
| `timer.c` | Application timing operations. |
| `glcd.c` | GLCD hardware initialization and control. |
| `glcd_graphics.c` | Graphics, text and drawing operations. |
| `dashboard.c` | Temperature, fuel and status display management. |
| `alert.c` | LED warning and alert control. |

### Dashboard Features

- Displays real-time temperature readings.
- Displays fuel percentage.
- Shows temperature and fuel bar graphs.
- Displays CAN communication status.
- Monitors Node 1 and Node 2 heartbeat messages.
- Detects node communication failures.
- Displays sensor fault and warning messages.
- Controls LED alerts based on system conditions.

### Output Display

The GLCD provides a graphical interface showing temperature, fuel level, node status and warning information.

<p align="center">
  <img src="test%20cases%20images/glcd_canboard.jpeg"
       alt="DashCore GLCD Output"
       width="85%">
  <br>
  <b>DashCore Dashboard Output</b>
</p>

---
## 🔗 CAN Communication Protocol

DashCore uses the Controller Area Network (CAN) protocol for communication between its three nodes.

Node 1 transmits temperature information, Node 2 transmits fuel information, and Node 3 receives and processes the messages to update the dashboard and generate alerts.

### CAN Communication Specifications

| Parameter | Specification |
|---|---|
| Communication Protocol | CAN |
| CAN Type | Classical CAN |
| CAN Identifier | 11-bit Standard Identifier |
| CAN Baud Rate | 125 kbps |
| Number of Nodes | 3 |
| Communication Mode | Multi-node communication |
| Data Format | CAN Data Frames |

### CAN Message Identifier Table

| CAN ID | Source Node | Message Type | Purpose |
|---|---|---|---|
| `0x100` | Node 1 | Overheat Warning | Indicates high-temperature condition. |
| `0x110` | Node 2 | Low Fuel Warning | Indicates low-fuel condition. |
| `0x200` | Node 1 | Temperature Data | Sends temperature information. |
| `0x210` | Node 2 | Fuel Data | Sends fuel percentage. |
| `0x700` | Node 1 | Heartbeat | Indicates Node 1 operating status. |
| `0x701` | Node 2 | Heartbeat | Indicates Node 2 operating status. |

### CAN Communication Flow Diagram

```mermaid
flowchart TD

    A["Node 1<br/>Temperature Monitoring"]
    B["Node 2<br/>Fuel Monitoring"]

    C["CAN Bus<br/>125 kbps"]

    D["Node 3<br/>CAN Reception"]

    E["Identify CAN Message ID"]
    F["Decode Received Data"]

    G["Temperature Information"]
    H["Fuel Information"]
    I["Heartbeat and Warning Status"]

    J["Update GLCD Dashboard"]
    K["Update LED Alerts"]

    A -->|"0x200, 0x100, 0x700"| C
    B -->|"0x210, 0x110, 0x701"| C

    C --> D
    D --> E
    E --> F

    F --> G
    F --> H
    F --> I

    G --> J
    H --> J
    I --> J
    I --> K

    style A fill:#d5f5e3,stroke:#229954,color:#000
    style B fill:#d5f5e3,stroke:#229954,color:#000
    style C fill:#d6eaf8,stroke:#2874a6,color:#000
    style D fill:#e8daef,stroke:#884ea0,color:#000
    style E fill:#fcf3cf,stroke:#d4ac0d,color:#000
    style F fill:#fcf3cf,stroke:#d4ac0d,color:#000
    style G fill:#d5f5e3,stroke:#229954,color:#000
    style H fill:#d5f5e3,stroke:#229954,color:#000
    style I fill:#fadbd8,stroke:#cb4335,color:#000
    style J fill:#d6eaf8,stroke:#2874a6,color:#000
    style K fill:#fadbd8,stroke:#cb4335,color:#000
```

### Heartbeat Monitoring

Heartbeat messages are periodically transmitted by Node 1 and Node 2 to indicate that they are operating.

Node 3 monitors these messages to detect communication problems.

| Condition | Node 3 Action |
|---|---|
| Heartbeat received normally | Marks the node as online. |
| Heartbeat not received during startup | Displays waiting status. |
| Heartbeat timeout | Marks the node as offline. |
| Heartbeat counter does not change | Detects a possible node communication fault. |

### Communication Fault Detection

Node 3 monitors CAN communication and identifies:

- Missing heartbeat messages.
- Node communication timeout.
- CAN communication errors.
- Sensor fault information.
- Non-operational node status.

When a fault is detected, Node 3 updates the dashboard and controls the appropriate warning indications.

---
## 📊 Dashboard and Alert System

Node 3 provides a graphical dashboard using a 128 × 64 GLCD and an eight-LED alert system.

The dashboard displays temperature, fuel percentage, communication status and warning messages. The LED system provides visual indications of different operating and fault conditions.

### GLCD Dashboard Features

| Feature | Description |
|---|---|
| Temperature Reading | Displays the received temperature value. |
| Fuel Reading | Displays the fuel percentage. |
| Temperature Bar Graph | Shows the temperature level visually. |
| Fuel Bar Graph | Shows the available fuel level. |
| CAN Status | Displays CAN communication status. |
| Node Status | Shows Node 1 and Node 2 status. |
| Warning Message | Displays active warning or fault information. |

### Dashboard Output

<p align="center">
  <img src="test%20cases%20images/glcd_canboard.jpeg"
       alt="DashCore GLCD Dashboard"
       width="85%">
  <br>
  <b>DashCore Graphical Dashboard</b>
</p>

### Warning Conditions

| Condition | Dashboard Indication |
|---|---|
| Normal Operation | NORMAL |
| High Temperature | HIGH TEMP |
| Low Fuel | LOW FUEL |
| Communication Fault | COMM FAULT |
| Node Offline | NODE OFFLINE |
| Sensor Failure | SENSOR FAULT |
| Startup | INITIALIZING |

### LED Alert System

The project uses eight LEDs to provide visual indications of system conditions.

The LED alert module receives the supervised system status and controls the corresponding LED indications.

### Dashboard and Alert Flow

```mermaid
flowchart TD

    A["Received CAN Data"]
    B["Node 3 Data Processing"]
    C["System Status Monitoring"]

    D["Temperature Status"]
    E["Fuel Status"]
    F["Communication Status"]
    G["Sensor Status"]

    H["Dashboard Update"]
    I["LED Alert Control"]

    J["128 x 64 GLCD"]
    K["8 LED Indicators"]

    A --> B
    B --> C

    C --> D
    C --> E
    C --> F
    C --> G

    D --> H
    E --> H
    F --> H
    G --> H

    D --> I
    E --> I
    F --> I
    G --> I

    H --> J
    I --> K
```

### Warning Output Screenshots

<table>
  <tr>
    <td align="center">
      <img src="test%20cases%20images/normal.jpeg" width="100%" alt="Normal operation">
      <br><b>Normal Operation</b>
    </td>
    <td align="center">
      <img src="test%20cases%20images/lowfuel.jpeg" width="100%" alt="Low fuel warning">
      <br><b>Low Fuel Warning</b>
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="test%20cases%20images/high%20temperature%20and%20low%20fuel.jpeg" width="100%" alt="High temperature and low fuel">
      <br><b>High Temperature and Low Fuel</b>
    </td>
    <td align="center">
      <img src="test%20cases%20images/sensor%20fault.jpeg" width="100%" alt="Sensor fault">
      <br><b>Sensor Fault</b>
    </td>
  </tr>
  <tr>
    <td align="center" colspan="2">
      <img src="test%20cases%20images/node%20offline.jpeg" width="70%" alt="Node offline">
      <br><b>Node Offline</b>
    </td>
  </tr>
</table>

---
## 🧪 Project Execution and Testing

DashCore was tested to verify sensor monitoring, CAN communication, dashboard operation, heartbeat supervision and fault detection.

### System Execution Sequence

1. Power ON all three microcontroller nodes.
2. Initialize the CAN communication interfaces.
3. Initialize the ADC, timer, GLCD and LED modules.
4. Node 1 starts temperature monitoring.
5. Node 2 starts fuel-level monitoring.
6. Both nodes transmit sensor information and heartbeat messages through CAN.
7. Node 3 receives and processes the CAN messages.
8. Node 3 updates the GLCD and controls the LED alerts.
9. The system continuously monitors communication and sensor conditions.

### Test Cases

| Test Case | Input / Condition | Expected Result |
|---|---|---|
| Normal Operation | Normal temperature and fuel level | Displays normal readings and status. |
| High Temperature | Temperature exceeds warning threshold | Displays HIGH TEMP warning. |
| Low Fuel | Fuel falls below warning threshold | Displays LOW FUEL warning. |
| Multiple Warnings | High temperature and low fuel | Alternates between warning messages. |
| Sensor Fault | Temperature or fuel sensor fault | Displays SENSOR FAULT. |
| Node Offline | Heartbeat timeout | Displays NODE OFFLINE. |
| CAN Communication Fault | CAN communication error | Displays COMM FAULT. |
| Startup | Waiting for initial sensor and heartbeat information | Displays INITIALIZING or waiting status. |

### Test Results – Dashboard Screenshots

The following screenshots demonstrate the observed system output under different test conditions.

| Test Condition | Output |
|---|---|
| Normal Operation | `test cases images/normal.jpeg` |
| High Temperature and Low Fuel | `test cases images/high temperature and low fuel.jpeg` |
| Low Fuel | `test cases images/lowfuel.jpeg` |
| Sensor Fault | `test cases images/sensor fault.jpeg` |
| Node Offline | `test cases images/node offline.jpeg` |

### Project Demonstration

The following videos demonstrate the hardware display and dashboard output.

- [Hardware Kit Display](videos/kit%20display.mp4)
- [Dashboard Output Display](videos/outputdisplay.mp4)

---
## 📁 Project Folder Structure

The project is organized into separate folders to make the source code, hardware components, test results and demonstration videos easy to access.

```text
DashCore/
│
├── Node1/
│   └── Temperature Monitoring Node
│
├── Node2/
│   └── Fuel Monitoring Node
│
├── Node3/
│   └── Dashboard and Monitoring Node
│
├── components/
│   ├── fuelguage.jpeg
│   ├── glcd.jpeg
│   ├── kit.jpeg
│   └── lm35.jpeg
│
├── test cases images/
│   ├── glcd_canboard.jpeg
│   ├── high temperature and low fuel.jpeg
│   ├── lowfuel.jpeg
│   ├── node offline.jpeg
│   ├── normal.jpeg
│   └── sensor fault.jpeg
│
└── videos/
    ├── kit display.mp4
    └── outputdisplay.mp4
```

### Folder Description

| Folder | Description |
|---|---|
| `Node1` | Contains the temperature monitoring node source code. |
| `Node2` | Contains the fuel monitoring node source code. |
| `Node3` | Contains the dashboard and CAN monitoring node source code. |
| `components` | Contains hardware component photographs. |
| `test cases images` | Contains screenshots of different system test conditions. |
| `videos` | Contains project demonstration videos. |

---
## 🚀 Future Enhancements

The DashCore project can be extended with additional features to improve monitoring, communication and dashboard functionality.

Possible future improvements include:

1. **Additional Sensor Integration:** Add sensors to monitor parameters such as battery voltage, engine speed and oil pressure.

2. **Wireless Monitoring:** Integrate Wi-Fi or Bluetooth for remote vehicle parameter monitoring.

3. **Advanced Dashboard:** Improve the GLCD interface with graphical indicators, animations and additional vehicle information.

4. **Data Logging:** Store sensor readings and warning events for later analysis.

5. **Enhanced Fault Detection:** Improve sensor diagnostics and CAN communication error handling.

6. **Scalability:** Add more CAN nodes to monitor additional vehicle parameters.

7. **Improved User Interface:** Add configurable warning thresholds and clearer visual alerts.

These enhancements can make DashCore a more feature-rich embedded vehicle monitoring prototype.

---
## 🎯 Conclusion

DashCore demonstrates the implementation of a multi-node embedded monitoring system using LPC2129 ARM7 microcontrollers and CAN communication.

The project successfully integrates temperature monitoring, fuel-level monitoring, heartbeat supervision, fault detection and real-time dashboard updates.

By using separate nodes for sensing and monitoring, the system demonstrates modular embedded system design and reliable communication between multiple microcontrollers.

This project provided practical experience in:

- Embedded C programming.
- ARM7 microcontroller programming.
- ADC and sensor interfacing.
- CAN protocol implementation.
- GLCD interfacing and display management.
- Real-time monitoring and fault detection.
- Hardware debugging and testing.

**DashCore showcases how multiple embedded nodes can work together to build a real-time vehicle parameter monitoring prototype.**

---
## 👨‍💻 Author

**Project Name:** DashCore – CAN-Based Digital Instrument Cluster

**Developed by:** Rajesh Reddy

**Domain:** Embedded Systems

**Technologies Used:** Embedded C, ARM7 LPC2129, CAN Protocol, ADC and GLCD.

### Acknowledgements

I would like to thank my mentors and faculty members for their guidance and support throughout the development of this project.

I also thank everyone who contributed valuable suggestions and technical support during the implementation and testing of DashCore.

---


<div align="center">

# 🌟 Thank You for Exploring DashCore!

### Every Signal Has a Story. Every Node Has a Purpose.

Thank you for taking the time to explore our project!

DashCore represents our journey into the world of embedded systems, sensor interfacing, CAN communication and real-time monitoring.

We hope this project inspires you to explore, experiment and build innovative embedded solutions.

💡 **Stay Curious. Keep Building. Keep Innovating.**

---

🚗 **DASHCORE**
*Smarter Monitoring Through Embedded Intelligence.*

⭐ If you found this project interesting, don't forget to give it a star!

**Happy Exploring!**

</div>

---
