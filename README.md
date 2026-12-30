# 🌞 Smart IoT Solar Tracker - A Comparative Analysis of Renewable Energy Harvesting Between Active Tracking and Fixed Solar Panels 

An ESP32-based dual-panel solar tracking testbed that benchmarks an active light-following panel against a fixed panel under identical illumination (through a 3W spotlight), streaming cumulative energy telemetry acquired via dual INA219 sensors for both panels to InfluxDB. Grafana fetches from InfluxDB and plots them for visualisation and analysis. A Python Streamlit interface controls the position of the 3W spotlight and allows both Automated and Manual Control of the spotlight.

> **🔒 Intellectual Property Note:** Core tracking/patent-related claims and select hardware details are omitted or summarized pending patent filing; this repository documents the reproducible system architecture, interfaces, and experimental validation.

---

## 🧩 Problem 
Fixed solar installations suffer from reduced power absorption due to suboptimal light incidence angles as the sun’s position changes throughout the day, loosing significant efficiency 
during early morning and late afternoon hours. Deploying active tracking systems without site-specific yield verification can lead to unjustified hardware overhead and unproven efficiency gains. While existing research papers have proposed systems like solar irradiation models and mechanical tracking loops, there is a lack of an integrated, low-cost IoT telemetry for real-time 
comparative data-driven yield benchmarking, thereby limiting their ability to provide continuous remote monitoring and verifiable telemetry across different operating conditions. 

## 🎯 Research Goal
To address the aforementioned problem, this project incorporates an ESP32 based live dual-panel benchmark—comparing fixed against active tracking panel under identical lighting conditions, logging electrical telemetry (cumulative energies of both panels) to evaluate the cumulative energy % efficiency gain of the tracking panel over the fixed panel, while also showing a live cumulative energy time series trend of both panels on the same plot.


## ✨ Key Features
- **Controlled A/B Benchmarking with sun mimicking spotlight:** Evaluates active solar tracking against a fixed reference panel under identical lighting conditions (through a 3W spotlight).
- **Dual-INA219 Sensor Electrical Metering:** Dual INA219 sensors capture voltage, current, and power metrics from both panels for comparative yield analysis.
- **Reliable Wired Telemetry:** Uses Ethernet to push cumulative energy data to InfluxDB (locally hosted) without relying on Wi-Fi.
- **Spotlight Control interface:** Uses a Python Streamlit interface to specify the sweep time (in minutes) for the 120-degree spotlight sweep. Additionally, it also allows the changing mode of control to "Manual" to manually rotate the spotlight using a potentiometer knob.
- **Interactive Inspection Layer:** Combines Grafana (locally hosted) dashboards (for the live cumulative energy comparison graphs and the percentage efficiency gain) and InfluxDB table views (for historical record analysis) foe experiment monitoring.
  

## 🛠️ Tech Stack
- **Firmware & Hardware:** 1-ESP32, LDR array, TowerPro MG996R Servo Motor, SG-90 Micro Servo Motor, 2-Arduino Uno's, Dual INA219 current-voltage sensors, W5500 Ethernet module, Cat6 - RJ45 Ethernet Cable.
- **Telemetry & Storage:** InfluxDB
- **UI's:** Grafana and Python Streamlit
- **Coding Platform:** Arduino IDE

## 🏗️ System Architecture Diagrams

### 1. SpotLight Actuation Architecture Using Arduino Uno-2:
<img width="920" height="92" alt="image" src="https://github.com/user-attachments/assets/55d066b9-9e92-428d-8ebd-2d22774bb818" />

### 2. Tracking Panel Actuation Architecture using Arduino Uno-1:
<img width="860" height="101" alt="image" src="https://github.com/user-attachments/assets/cf4a7867-80f5-4b25-8520-40de9b866558" />

### 3. ESP32 Data Acquisition & Visualization Pipeline:
<img width="760" height="535" alt="image" src="https://github.com/user-attachments/assets/e6a6ff9c-94ef-4cd7-aaa2-731af4d12cf2" />


## 🔌 Schematics (Circuit Wiring Diagrams)

### 1. Wiring diagram of Arduino-Uno 1 with two LDR’s and SG-90 Micro Servo Motor:
<img width="504" height="297" alt="image" src="https://github.com/user-attachments/assets/9110dfc6-a6fb-47e2-a8db-29cebadd0341" />

### 2. Wiring diagram of Arduino-Uno 2 with TowerPro MG996R Servo and Potentiometer:
<img width="504" height="326" alt="image" src="https://github.com/user-attachments/assets/fdb76b9e-5ac7-47a4-bc68-3542b00d68f1" />

### 3. Wiring diagram of ESP32 with INA219’s and Solar Panels:
<img width="509" height="453" alt="image" src="https://github.com/user-attachments/assets/5e65112f-aaa5-466e-a486-b35ab57ed75d" />


## 📸 Visual Output

The project includes real hardware implementation, a Python Streamlit interface, Grafana visualization, and an InfluxDB database interface for monitoring and analyzing solar panel performance.

### 1. Real Build Photo:
<img width="632" height="332" alt="image" src="https://github.com/user-attachments/assets/5a581057-2458-4bb6-b0ba-47be8584c038" />


### 2. Python Streamlit Spotlight Control Interface:
<img width="508" height="302" alt="image" src="https://github.com/user-attachments/assets/c36dd803-22a8-41b4-9b65-e377b3aee3a8" />

<img width="510" height="190" alt="image" src="https://github.com/user-attachments/assets/d9a845d4-f63d-4c47-b7c3-4f0a4855810d" />



### 3. Grafana Plot:
<img width="510" height="173" alt="image" src="https://github.com/user-attachments/assets/4e6b8237-d0ba-4064-8049-620b02720aa2" />


### 4. InfluxDB Database Table Interface:
<img width="510" height="138" alt="image" src="https://github.com/user-attachments/assets/604b7c66-d995-4a6f-8f4c-6130f7804b8d" />


## ✅ Results & Validation

- **Data Integrity:** Cross-checked live Grafana visualizations against raw InfluxDB records and Streamlit summaries to verify data consistency and confirm zero silent data drops during the testing period.

## 🚀 How to Run

### 1. Clone & Configure Firmware

Clone the repository and navigate to the project directory:

```bash
git clone <https://github.com/shouryasark-commits/smart-solar-tracker.git>
cd <smart-solar-tracker>
```

Open the `.ino` sketch in **Arduino IDE**.

- Verify the pin configurations and sensor address constants.
- Ensure that the required libraries are installed.
- Configure the necessary Wi-Fi and database connection settings.
- Store credentials securely outside version control.

> **Security Note:** Never commit Wi-Fi passwords, API tokens, or database credentials to GitHub.

### 2. Start Telemetry Backend

Launch **InfluxDB** and **Grafana** using local services or Docker.

- Start the InfluxDB database service.
- Create the required bucket and measurement for storing sensor readings.
- Configure the InfluxDB connection and authentication settings.
- Start Grafana and configure InfluxDB as a data source.
- Set up Grafana dashboards to visualize solar panel voltage, current, power, and other recorded parameters.

### 3. Run Python / Streamlit Interface

Install the required Python dependencies:

```bash
pip install -r requirements.txt
```

Launch the Streamlit application:

```bash
streamlit run app.py
```

The Streamlit interface provides visualization and monitoring of the solar panel measurements.

## Limitations

- **Sensor & Calibration Drift:** LDR sensor responses may vary due to aging, dust accumulation, and temperature changes, requiring periodic calibration.

- **Testbed Scope:** Bench-level and short-duration experiments do not fully represent long-term seasonal variations, extreme weather conditions, or component degradation.

- **Power Accounting:** The power consumed by the controller, sensors, and tracking actuators must be considered when calculating the net energy gain of the solar tracking system.

## Future Improvements

- **Advanced Energy Monitoring:** Integrate closed-loop irradiance monitoring and Maximum Power Point Tracking (MPPT) data logging to improve performance analysis.

- **Net Energy Analysis:** Calculate net energy gain after accounting for the power consumed by tracking motors and auxiliary electronic components.

- **Automated Calibration:** Implement automated sensor calibration routines to improve measurement accuracy and reliability.

- **Data Validation:** Introduce schema validation and unit consistency checks before writing sensor measurements to InfluxDB.

- **Sample Dataset:** Publish a sanitized sample CSV dataset so that reviewers can test the Streamlit interface and Grafana visualization pipeline without requiring physical hardware.


