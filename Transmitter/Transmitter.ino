#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"

/************************  LORA  ******************************/

#define LORA_SS 10
#define LORA_RST 9
#define LORA_DIO0 2

/************************  MAX30105  ******************************/

MAX30105 particleSensor;


int ecgValue;
int btemp;
const byte RATE_SIZE = 4;
byte rates[RATE_SIZE];
byte rateSpot;
long lastBeat;
float beatsPerMinute;
int beatAvg;
int FP = 1;

int BPM, SPO2, BODYTEMP;


void setup() {
  Wire.begin();
  Serial.begin(9600);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  while (!LoRa.begin(433E6)) {
    Serial.println("LoRa init failed. Retrying...");
    delay(1000);
  }

  // lora settings
  LoRa.setSyncWord(0xBB);
  LoRa.setSpreadingFactor(8);  // More reliable than SF7
  LoRa.setSignalBandwidth(125E3);
  LoRa.enableCrc();



  delay(50);
  // if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
  //   Serial.println("MAX30105 was not found. Please check wiring/power. ");
  //   while (1)
  //     ;
  // }
  //Serial.println("Place your index finger on the sensor with steady pressure.");
  //particleSensor.setup();
  //particleSensor.setPulseAmplitudeRed(0x0A);
  // particleSensor.setPulseAmplitudeGreen(0);
  // Serial.println("Sender ready!");


  // pinMode(LOP_PIN, INPUT);
  // pinMode(LOM_PIN, INPUT);
}

void sendCombinedData(float bpm, float spo2, float temp, int ecg, int f_state) {
  LoRa.beginPacket();
  LoRa.print("B:");
  LoRa.print(bpm, 1);
  LoRa.print(",S:");
  LoRa.print(spo2, 1);
  LoRa.print(",T:");
  LoRa.print(temp, 1);
  LoRa.print(",E:");
  LoRa.print(ecg);
  LoRa.print(",F:");
  LoRa.print(f_state);
  LoRa.endPacket();

  Serial.println("Sent full packet:");
  Serial.print("BPM: ");
  Serial.print(bpm);
  Serial.print("  SpO2: ");
  Serial.print(spo2);
  Serial.print("  Temp: ");
  Serial.print(temp);
  Serial.print("  ECG: ");
  Serial.print(ecg);
  Serial.print("  F: ");
  Serial.println(f_state);
}

void loop() {
  // max30102();
  sendCombinedData(BPM, SPO2, BODYTEMP, ecgVal, 0);
  delay(800);
}

void max30102() {
  long irValue = particleSensor.getIR();
  long redValue = particleSensor.getRed();
  int ecgVal = analogRead(ECG_PIN);

  if (checkForBeat(irValue)) {
    long delta = millis() - lastBeat;
    lastBeat = millis();
    beatsPerMinute = 60 / (delta / 1000.0);

    if (beatsPerMinute > 20 && beatsPerMinute < 255) {
      rates[rateSpot++] = (byte)beatsPerMinute;
      rateSpot %= RATE_SIZE;
      beatAvg = 0;
      for (byte x = 0; x < RATE_SIZE; x++) beatAvg += rates[x];
      beatAvg /= RATE_SIZE;
      if (beatAvg < 50) beatAvg += 27;

      BPM = beatAvg;

      if (irValue > 50000) {
        float R = redValue / (float)irValue;
        float SpO2 = -45.060 * pow(R, 2) + 30.354 * R + 94.845;
        SPO2 = SpO2;

        int temp = particleSensor.readTemperature();
        BODYTEMP = temp;

        sendCombinedData(BPM, SPO2, BODYTEMP, ecgVal, 0);
      }
    }
  } else if (irValue < 50000) {
    Serial.println("No finger?");
    sendCombinedData(BPM, SPO2, BODYTEMP, ecgVal, 1);

    delay(100);
    ecg();
  }
}


void ecg() {

  if ((digitalRead(LOP_PIN) == 1) || (digitalRead(LOM_PIN) == 1)) {
    Serial.println("Leads off!");
  } else {
    ecgValue = analogRead(ECG_PIN);
    LoRa.beginPacket();
    LoRa.print("E:");
    LoRa.print(ecgValue);
    LoRa.endPacket();
    Serial.print("Sent ECG: ");
    Serial.println(ecgValue);
    sendCombinedData(0, 0, 0, analogRead(ECG_PIN), 0);
    delay(100);
  }
}


