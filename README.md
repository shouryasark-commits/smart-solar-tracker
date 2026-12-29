# Smart IoT Solar Tracker - A Comparative Analysis of Renewable Energy Harvesting Between Active Tracking and Fixed Solar Panels 

An ESP32-based dual-panel solar tracking testbed that benchmarks an active light-following panel against a fixed panel under identical illumination (through a 3W spotlight), streaming cumulative energy telemetry acquired via dual INA219 sensors for both panels to InfluxDB. Grafana fetches from InfluxDB and plots them for visualisation and analysis. A Python Streamlit interface controls the position of the 3W spotlight and allows both Automated and Manual Control of the spotlight.

> **Intellectual Property Note:** Core tracking/patent-related claims and select hardware details are omitted or summarized pending patent filing; this repository documents the reproducible system architecture, interfaces, and experimental validation.

---

## Problem 
Fixed solar installations suffer from reduced power absorption due to suboptimal light incidence angles as the sun’s position changes throughout the day, loosing significant efficiency 
during early morning and late afternoon hours. Deploying active tracking systems without site-specific yield verification can lead to unjustified hardware overhead and unproven efficiency gains. While existing research papers have proposed systems like solar irradiation models and mechanical tracking loops, there is a lack of an integrated, low-cost IoT telemetry for real-time 
comparative data-driven yield benchmarking, thereby limiting their ability to provide continuous remote monitoring and verifiable telemetry across different operating conditions. 

## Research Goal
To address the aforementioned problem, this project incorporates an ESP32 based live dual-panel benchmark—comparing fixed against active tracking panel under identical lighting conditions, logging electrical telemetry (cumulative energies of both panels) to evaluate the cumulative energy % efficiency gain of the tracking panel over the fixed panel, while also showing a live cumulative energy time series trend of both panels on the same plot.


## Key Features
- **Controlled A/B Benchmarking with sun mimicking spotlight:** Evaluates active solar tracking against a fixed reference panel under identical lighting conditions (through a 3W spotlight).
- **Dual-INA219 Sensor Electrical Metering:** Dual INA219 sensors capture voltage, current, and power metrics from both panels for comparative yield analysis.
- **Reliable Wired Telemetry:** Uses Ethernet to push cumulative energy data to InfluxDB (locally hosted) without relying on Wi-Fi.
- **Spotlight Control interface:** Uses a Python Streamlit interface to specify the sweep time (in minutes) for the 120-degree spotlight sweep. Additionally, it also allows the changing mode of control to "Manual" to manually rotate the spotlight using a potentiometer knob.
- **Interactive Inspection Layer:** Combines Grafana (locally hosted) dashboards (for the live cumulative energy comparison graphs and the percentage efficiency gain) and InfluxDB table views (for historical record analysis) foe experiment monitoring.
  

## Tech Stack
- **Firmware & Hardware:** 1-ESP32, LDR array, TowerPro MG996R Servo Motor, SG-90 Micro Servo Motor, 2-Arduino Uno's, Dual INA219 current-voltage sensors, W5500 Ethernet module, Cat6 - RJ45 Ethernet Cable.
- **Telemetry & Storage:** InfluxDB
- **UI's:** Grafana and Python Streamlit
- **Coding Platform:** Arduino IDE

## System Architecture Diagrams

<img width="920" height="92" alt="image" src="https://github.com/user-attachments/assets/55d066b9-9e92-428d-8ebd-2d22774bb818" />
SpotLight Actuation Architecture Using Arduino Uno

<img width="860" height="101" alt="image" src="https://github.com/user-attachments/assets/cf4a7867-80f5-4b25-8520-40de9b866558" />
Tracking Panel Actuation Architecture using Arduino Uno

<img width="760" height="535" alt="image" src="https://github.com/user-attachments/assets/e6a6ff9c-94ef-4cd7-aaa2-731af4d12cf2" />
ESP32 Data Acquisition & Visualization Pipeline

### Per Component Pinout table


