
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
