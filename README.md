# IoT-Smart-Rural-Water-Distribution
An IoT system automating rural water grids to enforce a strict 55 LPCD limit per person. Using an ESP32 and flow sensors, it alerts families via SMS and closes a solenoid valve if quotas are exceeded. It divides villages into zones, comparing tank levels with household data to pinpoint pipeline leaks in real-time.
# IoT-Driven Zonal Technology and Telemetry System for Equitable Rural Water Distribution

An automated, IoT-enabled water distribution network architecture designed to enforce the standard **55 Liters Per Capita Per Day (LPCD)** mandate in rural communities while dynamically resolving sub-surface pipeline leakages in real-time.

## 🚀 Key Functional Architectures
* **Household Node Management (Micro-Tier):** Installs dynamic multiplier resource matching logic ($Total = Members \times 55\text{L}$) driven by an ESP32 edge processing unit and precise pulse-counting flow measurements to prevent hoarding.
* **Zonal District Telemetry (Macro-Tier):** Clusters target networks into logical pipeline areas. Relies on volumetric balance auditing via water-level sensing profiles compared with aggregated consumption reports to catch leaks instantly.

## 📊 Structural Design
Refer to the engineering layouts included inside the `Hardware/` directory:
* **System Architecture:** Detailed functional dependencies block layout (`Hardware/Block_Diagram.png`).
* **Electrical Interface Schematic:** Pin wiring map mapping the central controller connections to the peripheral valves, transceivers, and level meters (`Hardware/Schematic_Diagram.png`).

## 🛠️ Bill of Materials (BOM) Prototype Budget
The entire deployment architecture is cost-effective, with estimated total prototype fabrication costs matching **₹2,190**.

| Component Description | Qty | Target Operational Purpose |
| :--- | :---: | :--- |
| **ESP32 Core Microcontroller** | 1 | Manages system execution loop and data calculations. |
| **SIM800L GSM Cellular Module** | 1 | Executes edge telemetry tasks via SMS generation. |
| **JSN-SR04T Waterproof Ultrasonic Meter** | 1 | Monitors structural main tank parameters. |
| **YF-S201 Hall-Effect Flow Sensor** | 1 | Executes physical tap throughput analysis. |
| **12V DC Solenoid Valve** | 1 | Provides line isolation functions upon reaching limits. |
