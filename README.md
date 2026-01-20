# ZF Internship – IoT 

This repository contains a **sanitized simulation script** developed as part of my
internship work. The project demonstrates IoT communication logic used for
embedded system validation before deployment on hardware.

**Note:** Proprietary firmware and confidential company code are not included.
Project Overview
- Simulates a bus-based IoT node using MQTT
- Publishes UID data periodically
- Subscribes to control and ping topics
- Used to validate communication flow and backend integration
 
 Technical Details
 MQTT broker: `test.mosquitto.org`
 Communication protocol: MQTT
 Publish topic: `bus/<bus_no>/uid`
 Subscribe topics:
   `bus/<bus_no>/ping`
   `bus/<bus_no>/uid`

 Tools & Technologies
 Python
 MQTT (paho-mqtt)
 IoT system simulation
 Embedded systems communication concepts

  How to Run
```bash
pip install paho-mqtt
python zf_simul.py
