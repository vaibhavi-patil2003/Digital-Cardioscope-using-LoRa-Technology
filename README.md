
# Digital Cardioscope Using LoRa Technology

This project is a remote cardiac health monitoring system built using ESP32 and LoRa technology. It monitors a patient's heart rate, SpO₂, body temperature, and heart sounds. The main aim is to help doctors monitor patients from a distance without needing to be physically present with them.

## About the project

In remote and rural areas, patients may not always have easy access to doctors. This project helps by collecting the patient's health data and sending it wirelessly over a long distance using LoRa technology.

The system has two parts: a transmitter and a receiver. The transmitter collects the patient's health data and sends it to the receiver. The receiver displays the received data so that doctors can monitor the patient's condition remotely.

## How it works

- **Transmitter:** Sensors collect the patient's health data, and the ESP32 reads and processes it.
- **LoRa Communication:** The LoRa module sends the collected data wirelessly over a long distance.
- **Receiver:** Another ESP32 receives the data through the LoRa module.
- **Display:** The received health readings are displayed on an LCD or HMI.

## What I used

- ESP32 microcontroller
- Embedded C/C++
- LoRa communication
- MAX30102 sensor
- LM35 temperature sensor
- Audio sensing unit
- LCD/HMI

## Project structure

The project has two separate code files:

- `Transmitter/` – Code for collecting sensor data and sending it through LoRa.
- `Receiver/` – Code for receiving the data and displaying the readings.

## What I learned

Working on this project helped me understand wireless communication using LoRa, sensor interfacing with ESP32, and sending data between two microcontrollers.

## Author

Vaibhavi Patil
