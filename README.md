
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
## 🏗️ System Architecture

DashCore follows a distributed three-node architecture. Each node performs a specific task and communicates with the other nodes through the CAN bus.

### Architecture Overview

```mermaid
flowchart TD
    A["Node 1<br/>Temperature Monitoring<br/>LM35 + ADC"]
    B["Node 2<br/>Fuel Monitoring<br/>Fuel Sensor + ADC"]
    C["CAN Bus<br/>125 kbps"]
    D["Node 3<br/>Dashboard and Monitoring"]
    E["128 × 64 GLCD"]
    F["LED Alert System"]

    A --> C
    B --> C
    C --> D
    D --> E
    D --> F

## 🔧 Hardware Components

DashCore uses ARM7 microcontrollers, sensors, CAN communication hardware and a graphical display to implement real-time vehicle parameter monitoring.

### Hardware Requirements

| S.No | Component | Quantity | Purpose |
|---|---|---:|---|
| 1 | LPC2129 ARM7 Microcontroller | 3 | Controls the three independent nodes. |
| 2 | LM35 Temperature Sensor | 1 | Measures engine temperature. |
| 3 | Fuel Level Sensor | 1 | Measures the fuel level. |
| 4 | CAN Transceiver | As required | Provides the physical CAN bus interface. |
| 5 | 128 × 64 GLCD | 1 | Displays temperature, fuel and system status. |
| 6 | LEDs | 8 | Indicate system conditions and warnings. |
| 7 | ADC Interface | As required | Converts analog sensor signals into digital values. |
| 8 | Power Supply | As required | Provides power to the hardware. |
| 9 | Connecting Wires | As required | Connects the sensors and hardware modules. |

### Hardware Images

Add your actual hardware photographs here:

| Hardware Setup | Description |
|---|---|
| `assets/images/complete_hardware.jpg` | Complete DashCore hardware setup |
| `assets/images/node1.jpg` | Temperature monitoring node |
| `assets/images/node2.jpg` | Fuel monitoring node |
| `assets/images/node3.jpg` | Dashboard and monitoring node |
| `assets/images/glcd_display.jpg` | Graphical LCD output |

<!-- Add the images to the assets/images folder in your GitHub repository. -->

### Hardware Platform

| Specification | Details |
|---|---|
| Controller Architecture | ARM7 |
| Microcontroller | LPC2129 |
| Sensor Interface | ADC |
| Communication Interface | CAN |
| Display Interface | GLCD |
| Alert Interface | LEDs |

---
