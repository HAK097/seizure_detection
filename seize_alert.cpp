#include <SoftwareSerial.h>

#define x A0
#define y A1
#define z A2
#define threshold 500 // Adjust this threshold value as needed

int x_val;
int y_val;
int z_val;
bool alertSent = false; // Flag to track if alert has been sent

const int buzzerPin = 8; // Define the pin for the buzzer

SoftwareSerial A9G(10, 11); // RX, TX

String emergencyContacts[] = {"+919395354223", "+918686207825"}; // Add your emergency contact phone numbers here

void setup() {
  pinMode(x, INPUT);
  pinMode(y, INPUT);
  pinMode(z, INPUT);
  pinMode(buzzerPin, OUTPUT); // Set the buzzer pin as output
  Serial.begin(9600);
  A9G.begin(9600); // Initialize serial communication with A9G module
}

void loop() {
  x_val = analogRead(x);
  y_val = analogRead(y);
  z_val = analogRead(z);

  // Calculate the magnitude of acceleration vector
  float accelerationMagnitude = sqrt(pow(x_val, 2) + pow(y_val, 2) + pow(z_val, 2));

  Serial.print("Acceleration Magnitude: ");
  Serial.println(accelerationMagnitude);

  if (accelerationMagnitude > threshold && !alertSent) {
    // If seizure-like movement detected and alert not yet sent, turn on the buzzer
    digitalWrite(buzzerPin, HIGH);
    String location = getLocation(); // Get location data
    sendSMS(location); // Call function to send SMS with location
    makeCalls(); // Call function to make calls to emergency contacts
    alertSent = true; // Set alertSent flag to true
    delay(500); // Optional: Add a delay for the buzzer sound duration
  } else {
    // Otherwise, turn off the buzzer
    digitalWrite(buzzerPin, LOW);
  }
  
  delay(1000); // Optional: Adjust delay based on your requirements
}

void sendSMS(String location) {
  for (int i = 0; i < sizeof(emergencyContacts) / sizeof(emergencyContacts[0]); i++) {
    A9G.println("AT+CMGF=1"); // Set SMS mode to text mode
    delay(100);
    A9G.print("AT+CMGS=\""); 
    A9G.print(emergencyContacts[i]);
    A9G.println("\"");
    delay(2000);
    A9G.print("Seizure-like movement detected! Location: "); // SMS content with location
    A9G.println(location);
    A9G.println((char)26); // Ctrl+Z to indicate the end of the message
    delay(2000);
  }
}

void makeCall(String phoneNumber) {
  String command = "ATD" + phoneNumber + ";";
  A9G.println(command);
  delay(1000); // Adjust delay as needed
}

void makeCalls() {
  for (int i = 0; i < sizeof(emergencyContacts) / sizeof(emergencyContacts[0]); i++) {
    Serial.println("Calling " + emergencyContacts[i]); // Debugging statement
    makeCall(emergencyContacts[i]);
    delay(40000); // Wait for 20 seconds between calls
    checkCallStatus(); // Check if there's any error during call
  }
}

void checkCallStatus() {
  while (A9G.available()) {
    String response = A9G.readStringUntil('\n');
    Serial.println("Call Status: " + response);
    if (response.indexOf("ERROR") != -1) {
      Serial.println("Error during call!");
    }
  }
}

String getLocation() {
  A9G.println("AT+GPS=1"); // Command to request location
  A9G.println("AT+GPSRD=10"); // Command to request location
  A9G.println("AT+LOCATION=2"); // Command to request location
  delay(2000); // Wait for response
  String location ="";
  while (A9G.available()) {
    char c = A9G.read();
    location += c;
  }
  return location;
}