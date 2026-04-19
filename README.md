\# Adaptive Street Lighting Control System (ASL-LFC) 💡🏙️



Developed for \*\*CO1010: Programming for Engineers\*\* at the \*\*University of Peradeniya\*\*.



\## 🌟 Project Overview

Urban street lighting is essential but often energy-intensive due to static "always-on" systems. The \*\*ASL-LFC System\*\* introduces an intelligent management approach using \*\*Adaptive Dimming Control (ADC)\*\* and \*\*Luminous Flux Compensation\*\*.



By sensing vehicle headlight intensity and human presence, the system dynamically adjusts brightness, achieving a measured energy saving of \*\*48.05%\*\*.



\## ⚙️ How it Works

The system operates on a continuous feedback control loop with three functional layers:



1\. \*\*Perception (Sensors):\*\*

&#x20;   \* \*\*Sky LDR:\*\* Monitors ambient light for day/night transitions.

&#x20;   \* \*\*PIR Sensor (HC-SR501):\*\* Triggers 100% brightness for pedestrian safety.

&#x20;   \* \*\*Ultrasonic Sensor:\*\* Detects approaching vehicles to trigger dimming logic.

&#x20;   \* \*\*Road LDR:\*\* Measures incoming vehicle headlight intensity (Luminous Flux).

&#x20;   \* \*\*ACS712 Sensor:\*\* Provides real-time power monitoring and current draw data.



2\. \*\*Processing (Logic):\*\*

&#x20;   \* An \*\*Arduino UNO\*\* evaluates sensor inputs.

&#x20;   \* If a vehicle's headlights provide sufficient road illumination, the street lamp proportionally dims its output via \*\*PWM\*\*, minimizing grid current while maintaining safety.



3\. \*\*Execution:\*\*

&#x20;   \* An \*\*IRF520 MOSFET\*\* scales LED brightness smoothly.

&#x20;   \* Real-time data is displayed on an \*\*I2C LCD\*\* and logged to an \*\*SD Card\*\*.



\## 🔌 Circuit Architecture

!\[Circuit Diagram](03\_Design\_and\_Docs/circuit\_diagram.png)

\*Detailed hardware schematic featuring the Arduino UNO, sensor array, and MOSFET driver stage.\*



\## 📊 Data Analysis \& Visualization

The project includes an \*\*Object-Oriented Python analyzer\*\* (`data\_analyzer.py`) developed using \*\*NumPy\*\*, \*\*pandas\*\*, and \*\*Matplotlib\*\*. It processes raw CSV logs to visualize:

\* \*\*Luminous Flux Compensation:\*\* The inverse relationship between headlight intensity and LED output.

\* \*\*System Efficiency:\*\* A total energy reduction of \*\*48.05%\*\* based on sample traffic data.



\## 📂 Repository Structure

\* \*\*`/01\_Arduino\_Code`\*\*: Main C++ logic for the Arduino UNO.

\* \*\*`/02\_Python\_Analysis`\*\*: OOP-based analysis script and sample datasets (`pir\_data.csv`, `ultra.csv`).

\* \*\*`/03\_Design\_and\_Docs`\*\*: Circuit schematics, hardware images, and the full project proposal.



\---

\*\*Author:\*\* Ravija | 1st Year Undergraduate Engineering Student | University of Peradeniya





\## 👥 Contributors (Group B34)

\* \*\*E/24/108\*\* 

\* \*\*E/24/224\*\*

\* \*\*E/24/118\*\* (Ravija)

\* \*\*E/24/130\*\*

\* \*\*E/24/061\*\*

\* \*\*E/24/038\*\*

