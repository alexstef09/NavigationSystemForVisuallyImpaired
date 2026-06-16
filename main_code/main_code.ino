#include <SoftwareSerial.h>
#include <Adafruit_GPS.h>
#include <LowPower.h>

#define TRIGGER_PIN 2
#define ECHO_PIN 3
#define BUTTON_PIN 4
#define BUZZER_PIN 5
#define GPS_TX_PIN 6
#define GPS_RX_PIN 7
#define GSM_TX_PIN 8
#define GSM_RX_PIN 9

SoftwareSerial gpsSerial(GPS_TX_PIN, GPS_RX_PIN);
SoftwareSerial gsmSerial(GSM_TX_PIN, GSM_RX_PIN);
Adafruit_GPS gps(&gpsSerial);

void setup() {
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);
  gpsSerial.begin(9600);
  gsmSerial.begin(9600);

  gps.begin(9600);

  delay(2000);

  gpsSerial.flush();

  // Wait for the GSM module to initialize
  delay(2000);
  gsmSerial.println("AT");
  delay(1000);
  gsmSerial.println("AT+CMGF=1");
  delay(1000);
}

void loop() {
  float distance = measureDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance < 50) {
    activateBuzzer();
  }

  if (digitalRead(BUTTON_PIN) == LOW) {
    sendSMS();
  }

  gps.read();

  if (gps.newNMEAreceived()) {
    Serial.println(gps.lastNMEA());

    if (gps.parse(gps.lastNMEA())) {
      if (gps.fix) {
        Serial.print("Latitude: ");
        Serial.print(gps.latitudeDegrees, 6);
        Serial.print(", Longitude: ");
        Serial.println(gps.longitudeDegrees, 6);
      }
    }
  }

  // Enter low-power mode
  LowPower.powerDown(SLEEP_8S, ADC_OFF, BOD_OFF);
}

float measureDistance() {
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);

  float duration = pulseIn(ECHO_PIN, HIGH);
  float distance = (duration / 2) * 0.0343;

  return distance;
}

void activateBuzzer() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(1000);
  digitalWrite(BUZZER_PIN, LOW);
  delay(1000);
}

void sendSMS() {
  String phoneNumber = "0726 406 855";
  String message = "Am nevoie de asistenta, ma aflu intr-o situatie extrema.\nLocatie: ";
  String latitude = String(gps.latitudeDegrees, 6);
  String longitude = String(gps.longitudeDegrees, 6);
  message += "Lat: " + latitude + ", Long: " + longitude;

  gsmSerial.println("AT+CMGS=\"" + phoneNumber + "\"");
  delay(1000);
  gsmSerial.println(message);
  delay(1000);
  gsmSerial.println((char)26); // End of message character
  delay(1000);
}
