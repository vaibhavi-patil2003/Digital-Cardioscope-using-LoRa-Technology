//RX HMI
#include <Wire.h>
#include "WiFi.h"
#include <TFT_eSPI.h>
#include <SPI.h>

#define BUZZER_PIN 32 

TFT_eSPI tft = TFT_eSPI();

void displayHealthData();
void drawECGWave();
void updateWaveAmplitude();

const int screenWidth = 480;
const int screenHeight = 320;
const int ecgBackgroundColor = tft.color565(7, 7, 10);
const int ecgWaveColor = tft.color565(0, 195, 0);
int ecgWaveSpeed = 5;
const int ecgBaseY = screenHeight - 80;
int pauseBetweenBeats;
int ecgWaveAmplitude = 0;
unsigned long previousMillis = 0;
const unsigned long interval = 10;

// Simulated health parameters with random fluctuations
float SpO2 = 98.0;
int beatAvg = 72;
float temperature = 36.6;

float previousSpO2 = -1.0;
int previousHeartRate = -1;
float previousTemperature = -1.0;

void setup() {
  Serial.begin(9600);

  tft.init();
  tft.setRotation(1);
  tft.setTextSize(3);
  tft.setTextColor(TFT_WHITE);
  tft.setFreeFont(&FreeSerifBold12pt7b);
  tft.fillScreen(ecgBackgroundColor);
  tft.setTextColor(TFT_WHITE);

  int boxX = 4;   // X position of the box
  int boxY = 4;   // Y position of the box
  int boxWidth = 470;   // Width of the box
  int boxHeight = 310;   // Height of the box

  // Draw a bold border around the waveform box (5 pixels thick)
  for (int i = 0; i < 3; i++) {
    tft.drawRect(boxX - i, boxY - i, boxWidth + i * 2, boxHeight + i * 2, TFT_WHITE);
  }

  tft.setCursor(35, 180);
  tft.print("WELCOME");
  digitalWrite(BUZZER_PIN, HIGH); // Turn on buzzer
  delay(2000);
  pinMode(BUZZER_PIN, OUTPUT); // Set buzzer pin as output
  tft.setTextSize(1);
  tft.fillScreen(ecgBackgroundColor);
  tft.setTextColor(TFT_WHITE);
  digitalWrite(BUZZER_PIN, LOW); // Turn off buzzer
}

void loop() {
  unsigned long currentMillis = millis();
  
  // Add small random fluctuations to simulate real data
  if (currentMillis - previousMillis >= 1000) { // Change values every second
    previousMillis = currentMillis;
    
    // Random fluctuations (±10% of base value)
    SpO2 = constrain(98.0 + random(-10, 10)/10.0, 90.0, 100.0);
    beatAvg = constrain(72 + random(-10, 10), 60, 100);
    temperature = constrain(36.6 + random(-10, 10)/10.0, 35.0, 38.0);
    
    Serial.print("SpO2: "); Serial.print(SpO2);
    Serial.print("%, Heart Rate: "); Serial.print(beatAvg);
    Serial.print(" bpm, Temperature: "); Serial.print(temperature);
    Serial.println(" C");
  }
  
  displayHealthData();
  updateWaveAmplitude();
  drawECGWave();
}

void drawECGWave() {
  // Define the rectangle box dimensions for the waveform
  int boxX = 20;   // X position of the box
  int boxY = 10;   // Y position of the box
  int boxWidth = screenWidth - 40;   // Width of the box
  int boxHeight = 160;   // Height of the box

  // Draw a bold border around the waveform box (5 pixels thick)
  for (int i = 0; i < 3; i++) {
    tft.drawRect(boxX - i, boxY - i, boxWidth + i * 2, boxHeight + i * 2, TFT_WHITE);
  }

  // Clear the inside of the waveform box before redrawing
  tft.fillRect(24, 12, 434, 156, ecgBackgroundColor);

  // Starting point for the wave
  int lastX = boxX;         
  int lastY = boxY + boxHeight / 1.3; // Baseline Y level for the wave

  // Custom variables for each wave
  int waveShift1 = 2;  // No shift for the 1st wave
  int waveShift2 = 11; // Shift 2nd wave slightly to the right
  int waveShift3 = 22; // Shift 3rd wave slightly more to the right

  int amplitude1 = ecgWaveAmplitude;      // Amplitude for wave 1
  int amplitude2 = ecgWaveAmplitude - 5;  // Amplitude for wave 2 (adjusted lower)
  int amplitude3 = ecgWaveAmplitude + 5;  // Amplitude for wave 3 (adjusted higher)

  int totalCycles = 3;  // Number of complete waves
  int cycleLength1 =  boxWidth / totalCycles;  // Length for wave 1 cycle
  int cycleLength2 = boxWidth / totalCycles;  // Length for wave 2 cycle
  int cycleLength3 =  boxWidth / totalCycles;  // Length for wave 3 cycle

  // Draw the static ECG wave pattern within the box
  for (int x = 0; x < boxWidth; x += ecgWaveSpeed) {
    int y;
    displayHealthData();

    // Calculate which wave we're in
    int waveNumber = x / cycleLength1; // Determine if we are in 1st, 2nd, or 3rd wave

    // Adjust x position based on the wave number for shifting
    int xAdjusted = x;
    int currentAmplitude = amplitude1;
    int currentCycleLength = cycleLength1;

    if (waveNumber == 0) {
      xAdjusted = x + waveShift1; // 1st wave
      currentAmplitude = amplitude1;
      currentCycleLength = cycleLength1;
    } else if (waveNumber == 1) {
      xAdjusted = x + waveShift2; // 2nd wave
      currentAmplitude = amplitude2;
      currentCycleLength = cycleLength2;
    } else if (waveNumber == 2) {
      xAdjusted = x + waveShift3; // 3rd wave
      currentAmplitude = amplitude3;
      currentCycleLength = cycleLength3;
    }

    // Calculate the current position in the ECG cycle for each wave
    int position = xAdjusted % currentCycleLength;  // Modulo to loop wave cycle within each third of the boxWidth

    // Refined ECG waveform definition for each wave based on position
    if (position < currentCycleLength * 0.1) { 
      y = boxY + boxHeight / 1.3 - currentAmplitude / 6; // P wave (smaller bump)
    } else if (position < currentCycleLength * 0.2) { 
      y = boxY + boxHeight / 1.3; // PR interval (baseline)
    } else if (position < currentCycleLength * 0.25) { 
      y = boxY + boxHeight / 1.3 + currentAmplitude / 8; // Q wave (slight dip)
    } else if (position < currentCycleLength * 0.28) { 
      y = boxY + boxHeight / 1.3 - currentAmplitude; // R peak (sharp rise)
      
      // Activate buzzer only at R peak if it's not already on
      if (currentAmplitude > 5) {
        digitalWrite(BUZZER_PIN, HIGH); // Turn on buzzer
      }
    } else if (position < currentCycleLength * 0.31) { 
      y = boxY + boxHeight / 1.3 + currentAmplitude / 8; // S wave (sharp drop)
    } else if (position < currentCycleLength * 0.36) { 
      y = boxY + boxHeight / 1.3 + currentAmplitude / 12; // ST segment (slight rise)
      digitalWrite(BUZZER_PIN, LOW); // Turn off buzzer
    } else if (position < currentCycleLength * 0.47) { 
      y = boxY + boxHeight / 1.3 + currentAmplitude / 5; // T wave (smooth peak)
    } else { 
      y = boxY + boxHeight / 1.3; // Return to baseline
    }

    // Draw a bolder line from the last point to the current point
    for (int j = 0; j < 1; j++) { // Draw the line multiple times to thicken it
      tft.drawLine(lastX + j, lastY, lastX + ecgWaveSpeed + j, y, ecgWaveColor);
    }

    // Update lastX and lastY for the next line segment
    lastX += ecgWaveSpeed;
    lastY = y;
  }
}

void displayHealthData() {
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE);
  tft.setFreeFont(&FreeSerifBold12pt7b);
  int spO2Y = 210;
  int heartRateY = 250;
  int temperatureY = 290;

  // Update SpO2
  if (SpO2 != previousSpO2) {
    // Clear the area for the SpO2 display
    tft.fillRect(10, spO2Y - 20, 300, 40, ecgBackgroundColor); // Clear previous value
    tft.setCursor(20, spO2Y);
    tft.print("SPO2: ");
    tft.print(SpO2, 1);  // Print as float with 1 decimal place
    tft.println("%");
    previousSpO2 = SpO2; // Update previous value
  }

  // Update Heart Rate
  if (beatAvg != previousHeartRate) {
    // Clear the area for the heart rate display
    tft.fillRect(10, heartRateY - 20, 300, 40, ecgBackgroundColor); // Clear previous value
    tft.setCursor(20, heartRateY);
    tft.print("Heart Rate: ");
    tft.print(beatAvg);  // Print heart rate as an integer
    tft.println(" bpm");
    previousHeartRate = beatAvg; // Update previous value
  }

  // Update Body Temperature
  const float tempThreshold = 0.1; // Set a threshold for temperature change
  if (fabs(temperature - previousTemperature) > tempThreshold) {
    // Clear the area for the body temperature display
    tft.fillRect(10, temperatureY - 20, 300, 40, ecgBackgroundColor); // Clear previous value
    tft.setCursor(20, temperatureY);
    tft.print("Body Temperature: ");
    tft.print(temperature, 1);  // Print as float with 1 decimal place
    tft.println(" C");
    previousTemperature = temperature; // Update previous value
  }
}

void updateWaveAmplitude() {
  if (beatAvg == 0) {
    ecgWaveAmplitude = 0;
  } else if (beatAvg > 50) {
    ecgWaveAmplitude = map(beatAvg, 25, 60, 75, 100);
  } else {
    ecgWaveAmplitude = 50;
  }
}


