#include <Arduino.h>
#include <Wire.h>
#include <math.h>

/** I2C stuff **/
#define SDAM_Pin 5   // select ESP32  I2C pins
#define SCLM_Pin 6
// Define the address of the probe. Here 0x7A is the address of regular probes. 
// If you're using multi-probes, the ones with a "2" on the back have address 0x7B
#define I2C_FREQ 400000

#define READ_DELAY 10

// Variable to store the found probe address
int probe_address = 0x70;

/** Data variables**/
uint8_t rawBytesData[12]={};
int16_t data_airspeed = 0;
int16_t data_airspeed_filtered =0;
int16_t data_NS = 0;
int16_t data_NS_filtered = 0;
int16_t data_EW = 0;
int16_t data_EW_filtered = 0;

double angle_NS = 0;
double angle_NS_filtered = 0;
double angle_EW = 0;
double angle_EW_filtered = 0;
double airspeed = 0;
double airspeed_filtered = 0;

char buffer[100];

portMUX_TYPE i2cMux = portMUX_INITIALIZER_UNLOCKED; // Mutex for protecting the I2C data, used to ensure thread-safe access to the I2C data
portMUX_TYPE logMux = portMUX_INITIALIZER_UNLOCKED; // Mutex for protecting the log buffer index, used to ensure thread-safe access to the log buffer index

int find_address() {
  byte error;
  int address = 0;

  // Try all possible addresses from 0x70 to 0x7D
  for (int i = 0x70; i <= 0x7F; i++) {
    Wire.beginTransmission(i);
    error = Wire.endTransmission();
    if (error == 0) {
      address = i; // If no error, set the address
      break; // Exit the loop if a valid address is found
    }
  }
  return address; // Return the found address or 0 if none was found
}

// Main read task function

void setup() {
  
  byte error;

  Serial.begin(230400);
  delay(100);  //delay for serial

  //begin standard wire for the probe
  Wire.begin(SDAM_Pin,SCLM_Pin,I2C_FREQ);

  delay(300) ; // Wait for the probe to initialize

  probe_address = find_address(); // Find the probe address

  // If no probe address was found, print an error message and stop the program
  if (probe_address == 0) {
    Serial.println("No probe found!"); // If no probe address was set, print an error message
    while (true) {
      delay(1000); // Wait indefinitely
    }
  }

  // Print the found probe address
  Serial.print("Found probe at address: 0x");
  Serial.println(probe_address, HEX);
}

void loop() {
  
  // Read the probe data
  // Request 12 bytes from the probe
  Wire.requestFrom(probe_address, 12); // request 12 bytes from the probe
  // Grab the bytes data from the probe
  for(int i=0;i<12;i++){
    int c = Wire.read(); // receive a byte as character
    rawBytesData[i]=c;
  }

  // translate the bytes into relevant data
  data_airspeed = (((int16_t)rawBytesData[0]) << 8) | rawBytesData[1];
  data_airspeed_filtered = (((int16_t)rawBytesData[2]) << 8) | rawBytesData[3];
  data_NS = (((int16_t)rawBytesData[4]) << 8) | rawBytesData[5];
  data_NS_filtered = (((int16_t)rawBytesData[6]) << 8) | rawBytesData[7];
  data_EW = (((int16_t)rawBytesData[8]) << 8) | rawBytesData[9];
  data_EW_filtered = (((int16_t)rawBytesData[10]) << 8) | rawBytesData[11];

  // Convert the data to the correct units
  airspeed = double(data_airspeed) / 100.0f;
  airspeed_filtered = double(data_airspeed_filtered) / 100.0f;
  angle_NS = double(data_NS) / 100.0f;
  angle_NS_filtered = double(data_NS_filtered) / 100.0f;
  angle_EW = double(data_EW) / 100.0f;
  angle_EW_filtered = double(data_EW_filtered) / 100.0f;
  
  // Print the data to the serial port

  snprintf(buffer, sizeof(buffer), "%.3f;%.3f;%.3f;%.3f;%.3f;%.3f;0x%X\n",
    airspeed, airspeed_filtered,
    angle_NS, angle_NS_filtered,
    angle_EW, angle_EW_filtered,
    probe_address);
  Serial.print(buffer);

  delay(READ_DELAY); // Delay to control the frequency of reading the probe data
}