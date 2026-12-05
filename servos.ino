#include <Servo.h>

Servo lowerServo;
Servo upperServo;

String command = "";

const int lowerPin = 6;
const int upperPin = 9;

void setup() {
  // USB Serial Monitor
  Serial.begin(115200);

  // Communication with ESP32
  Serial1.begin(9600);

  lowerServo.attach(lowerPin);
  upperServo.attach(upperPin);

  // Default servo positions
  lowerServo.write(0);
  upperServo.write(90);

  Serial.println("Arduino Mega ready!");
}

void loop() {

  if (Serial1.available()) {

    // input command (via ESP32)
    command = Serial1.readStringUntil('\n');
    command.trim();

    Serial.print("Received from ESP32: "); // check communication between ESP32 and Arduino
    Serial.println(command);

    // move upper or lower servo according to command
    if (command == "lower(0)") {
      lowerServo.write(0);
    } 
    else if (command == "lower(45)") {
      lowerServo.write(45);
    } 
    else if (command == "lower(90)") {
      lowerServo.write(90);
    } 
    else if (command == "lower(135)") {
      lowerServo.write(135);
    } 
    else if (command == "lower(180)") {
      lowerServo.write(180);
    } 
    else if (command == "upper(0)") {
      upperServo.write(0);
    } 
    else if (command == "upper(45)") {
      upperServo.write(45);
    } 
    else if (command == "upper(90)") {
      upperServo.write(90);
    } 
    else if (command == "upper(135)") {
      upperServo.write(135);
    } 
    else if (command == "upper(180)") {
      upperServo.write(180);
    }
  }
}
