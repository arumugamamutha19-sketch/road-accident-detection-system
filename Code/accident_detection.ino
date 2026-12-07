
/*
  PROJECT: Road Accident Detection and Automatic
           Emergency Alert System

  CONTROLLER: Arduino Uno

  COMPONENTS:
  - MPU6050 Accelerometer and Gyroscope
  - Vibration Sensor
  - GPS NEO-6M
  - GSM SIM800L
  - Buzzer
  - Push Button

  LIBRARIES REQUIRED:
  - Adafruit MPU6050
  - Adafruit Unified Sensor
  - TinyGPS
  - SoftwareSerial
  - Wire

  NOTE:
  This is an academic prototype. Sensor thresholds
  require calibration and real hardware testing.
*/

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_MPU6050.h>
#include <SoftwareSerial.h>
#include <TinyGPS.h>

// ---------------- PIN CONFIGURATION ----------------

// GSM: Arduino RX, TX
SoftwareSerial gsmSerial(10, 11);

// GPS: Arduino RX, TX
SoftwareSerial gpsSerial(4, 5);

// Sensors and output pins
#define VIBRATION_PIN 2
#define CANCEL_SWITCH 3
#define BUZZER_PIN 13

// ---------------- OBJECTS ----------------

Adafruit_MPU6050 mpu;
TinyGPS gps;

// ---------------- EMERGENCY CONTACTS ----------------

// Replace these placeholders with your own numbers
// before testing. Never publish personal numbers.

const char PHONE_NUMBER_1[] = "+91XXXXXXXXXX";
const char PHONE_NUMBER_2[] = "+91XXXXXXXXXX";
const char PHONE_NUMBER_3[] = "+91XXXXXXXXXX";

// Vehicle information
const char VEHICLE_NUMBER[] = "YOUR_VEHICLE_NUMBER";
const char VEHICLE_NAME[] = "YOUR_VEHICLE_NAME";

// ---------------- SENSOR SETTINGS ----------------

// Prototype threshold; calibrate using actual hardware
const float ACCIDENT_THRESHOLD = 3.0;

// Time allowed to cancel a suspected accident
const unsigned long CANCEL_TIME = 10000;

// GPS coordinate validity
const unsigned long GPS_MAX_AGE = 5000;

// ---------------- GLOBAL VARIABLES ----------------

float latitude = 0.0;
float longitude = 0.0;

bool accidentDetected = false;
bool alertCancelled = false;
bool gpsValid = false;

// ---------------- FUNCTION DECLARATIONS ----------------

void readGPS();
bool checkAccident();
void handleAccident();
bool cancellationCountdown();
void makeCall();
void sendSMS(const char *phoneNumber);
void activateBuzzer();
void deactivateBuzzer();

// ======================================================
// SETUP
// ======================================================

void setup() {

  Serial.begin(9600);

  gsmSerial.begin(9600);
  gpsSerial.begin(9600);

  pinMode(VIBRATION_PIN, INPUT);
  pinMode(CANCEL_SWITCH, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  deactivateBuzzer();

  Serial.println();
  Serial.println("=================================");
  Serial.println(" ROAD ACCIDENT DETECTION SYSTEM");
  Serial.println("=================================");

  // Initialize MPU6050
  Wire.begin();

  if (!mpu.begin()) {

    Serial.println("ERROR: MPU6050 not detected!");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("MPU6050 initialized successfully.");

  // Accelerometer configuration
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);

  // Gyroscope configuration
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);

  // Filter configuration
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("Sensor configuration completed.");

  delay(1000);

  // Initialize GSM text mode
  gsmSerial.println("AT");
  delay(1000);

  gsmSerial.println("AT+CMGF=1");
  delay(1000);

  Serial.println("System is ready.");
}

// ======================================================
// MAIN LOOP
// ======================================================

void loop() {

  // Continuously update GPS coordinates
  readGPS();

  // Check accident-related sensor conditions
  if (checkAccident()) {

    Serial.println();
    Serial.println("POSSIBLE ACCIDENT DETECTED!");

    accidentDetected = true;
    alertCancelled = false;

    handleAccident();
  }

  delay(200);
}

// ======================================================
// GPS FUNCTION
// ======================================================

void readGPS() {

  gpsSerial.listen();

  while (gpsSerial.available()) {

    char gpsData = gpsSerial.read();

    gps.encode(gpsData);
  }

  unsigned long age;

  gps.f_get_position(&latitude, &longitude, &age);

  gpsValid =
    (age != TinyGPS::GPS_INVALID_AGE) &&
    (age <= GPS_MAX_AGE) &&
    (latitude >= -90.0 && latitude <= 90.0) &&
    (longitude >= -180.0 && longitude <= 180.0);

}

// ======================================================
// ACCIDENT DETECTION FUNCTION
// ======================================================

bool checkAccident() {

  sensors_event_t acceleration;
  sensors_event_t gyro;
  sensors_event_t temperature;

  mpu.getEvent(&acceleration, &gyro, &temperature);

  // Calculate acceleration magnitude
  float totalAcceleration = sqrt(
    acceleration.acceleration.x *
    acceleration.acceleration.x +

    acceleration.acceleration.y *
    acceleration.acceleration.y +

    acceleration.acceleration.z *
    acceleration.acceleration.z
  );

  // Calculate deviation from normal gravity
  float accelerationChange =
    fabs(totalAcceleration - 9.81);

  // Read vibration sensor
  int vibration = digitalRead(VIBRATION_PIN);

  Serial.print("Acceleration magnitude: ");
  Serial.println(totalAcceleration);

  Serial.print("Acceleration change: ");
  Serial.println(accelerationChange);

  Serial.print("Vibration: ");
  Serial.println(vibration);

  // Prototype detection condition
  if ((accelerationChange > ACCIDENT_THRESHOLD) ||
      (vibration == HIGH)) {

    return true;
  }

  return false;
}

// ======================================================
// ACCIDENT HANDLING FUNCTION
// ======================================================

void handleAccident() {

  Serial.println("Starting cancellation countdown...");

  // Allow user to cancel a suspected accident
  if (cancellationCountdown()) {

    Serial.println("Emergency alert cancelled.");

    deactivateBuzzer();

    accidentDetected = false;

    return;
  }

  Serial.println("Emergency alert activated!");

  activateBuzzer();

  // Refresh GPS coordinates
  readGPS();

  // Make emergency call to primary contact
  makeCall();

  // Send SMS to three emergency contacts
  sendSMS(PHONE_NUMBER_1);

  delay(1000);

  sendSMS(PHONE_NUMBER_2);

  delay(1000);

  sendSMS(PHONE_NUMBER_3);

  Serial.println("Emergency notification sequence completed.");

  deactivateBuzzer();

  // Prevent repeated alerts from the same event
  Serial.println("Waiting for sensor conditions to return to normal.");

  while (checkAccident()) {

    readGPS();

    delay(500);
  }

  accidentDetected = false;

  Serial.println("System monitoring resumed.");
}

// ======================================================
// CANCELLATION COUNTDOWN
// ======================================================

bool cancellationCountdown() {

  unsigned long startTime = millis();

  while (millis() - startTime < CANCEL_TIME) {

    readGPS();

    Serial.println("Press cancel button to stop the alert.");

    if (digitalRead(CANCEL_SWITCH) == LOW) {

      delay(50);

      if (digitalRead(CANCEL_SWITCH) == LOW) {

        return true;
      }
    }

    delay(200);
  }

  return false;
}

// ======================================================
// GSM CALL FUNCTION
// ======================================================

void makeCall() {

  Serial.println("Calling emergency contact...");

  gsmSerial.listen();

  gsmSerial.print("ATD");
  gsmSerial.print(PHONE_NUMBER_1);
  gsmSerial.println(";");

  // Call duration
  delay(10000);

  // End call
  gsmSerial.println("ATH");

  delay(1000);

  Serial.println("Call sequence completed.");
}

// ======================================================
// GSM SMS FUNCTION
// ======================================================

void sendSMS(const char *phoneNumber) {

  Serial.print("Sending SMS to: ");
  Serial.println(phoneNumber);

  gsmSerial.listen();

  // Set SMS text mode
  gsmSerial.println("AT+CMGF=1");

  delay(1000);

  // Enter recipient number
  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(phoneNumber);
  gsmSerial.println("\"");

  delay(1000);

  // Emergency message
  gsmSerial.print("POSSIBLE ROAD ACCIDENT DETECTED!");

  gsmSerial.print("\nVehicle Number: ");
  gsmSerial.print(VEHICLE_NUMBER);

  gsmSerial.print("\nVehicle Name: ");
  gsmSerial.print(VEHICLE_NAME);

  gsmSerial.print("\nLocation: ");

  if (gpsValid) {

    gsmSerial.print("http://maps.google.com/maps?q=");

    gsmSerial.print(latitude, 6);

    gsmSerial.print(",");

    gsmSerial.print(longitude, 6);
  }
  else {

    gsmSerial.print("GPS location unavailable.");
  }

  // Send SMS using CTRL+Z
  gsmSerial.write(26);

  delay(3000);

  Serial.println("SMS transmission command completed.");
}

// ======================================================
// BUZZER FUNCTIONS
// ======================================================

void activateBuzzer() {

  digitalWrite(BUZZER_PIN, HIGH);
}

void deactivateBuzzer() {

  digitalWrite(BUZZER_PIN, LOW);
}
