
<div align="center">

# 🚗 DashCore
### CAN-Based Digital Instrument Cluster

**A Multi-Node Embedded System for Real-Time Vehicle Parameter Monitoring**

---

Welcome to **DashCore**!

DashCore is an embedded systems project designed to monitor vehicle parameters such as engine temperature and fuel level using multiple ARM7 microcontrollers communicating through the CAN protocol.

The system collects sensor data, monitors communication between nodes, and displays real-time information and warning alerts on a graphical LCD.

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

### Hardware Photographs

Add actual photographs of your project below.

<p align="center">
  <img src="assets/images/complete_hardware.jpg" width="80%" alt="Complete DashCore Hardware Setup">
  <br>
  <b>Complete DashCore Hardware Setup</b>
</p>

<p align="center">
  <img src="assets/images/node1.jpg" width="45%" alt="Node 1">
  <img src="assets/images/node2.jpg" width="45%" alt="Node 2">
  <br>
  <b>Node 1 – Temperature Monitoring | Node 2 – Fuel Monitoring</b>
</p>

<p align="center">
  <img src="assets/images/node3.jpg" width="60%" alt="Node 3">
  <br>
  <b>Node 3 – Dashboard and Monitoring</b>
</p>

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

---
