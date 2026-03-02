#include <ESP8266WiFi.h>

// WiFi credentials - UPDATE THESE WITH YOUR NETWORK DETAILS
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Server and client objects
WiFiClient client;
WiFiServer server(80);
String command = "";

// Motor control pins
const int motorPin1 = 5;  // D1
const int motorPin2 = 4;  // D2
const int enableA = 0;    // D3

const int motorPin3 = 14;  // D5
const int motorPin4 = 12;  // D6
const int enableB = 2;    // D7 - PWM for motor B

int speed = 102;  // Default speed

void setup() {
  Serial.begin(9600);
  initializePins();
  connectToWiFi();
  server.begin();
}

void loop() {
  client = server.available();
  if (!client) return;
  
  handleClient();
  client.stop();
  //Serial.println("Client Disconnected.");
}

// Initialize motor control pins as outputs
void initializePins() {
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  pinMode(enableA, OUTPUT);
  pinMode(motorPin3, OUTPUT);
  pinMode(motorPin4, OUTPUT);
  pinMode(enableB, OUTPUT);
}

// Connect to WiFi
void connectToWiFi() {
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

// Handle incoming client requests
void handleClient() {
  command = checkClient();
  Serial.println(command);
  
  if (command.length() > 0) {
    executeCommand(command);
  }
}

// Check client request and extract command
String checkClient() {
  while (!client.available()) delay(1);
  String request = client.readStringUntil('\r');
  request.remove(0, 5);
  request.remove(request.length() - 9, 9);
  return request;
}

// Execute the received command
void executeCommand(String command) {
  if (command == "I") {
    moveForward();
  } else if (command == "J") {
    moveBackward();
  } else if (command == "K") {
    moveLeft();
  } else if (command == "L") {
    moveRight();
  } else if (command == "O") {
    stopMotors();
  } else if (isInteger(command)) {
    setSpeed(command.toInt());
  }
  else{
    stopMotors();
  }
  sendBackEcho(command);
}

// Motor control functions
void moveForward() {
  //Serial.println("FORWARD");
  digitalWrite(motorPin1, HIGH);
  digitalWrite(motorPin2, LOW);
  analogWrite(enableA, speed);
  digitalWrite(motorPin3, HIGH);
  digitalWrite(motorPin4, LOW);
  analogWrite(enableB, speed);
}

void moveBackward() {
  //Serial.println("BACKWARD");
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, HIGH);
  analogWrite(enableA, speed);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin4, HIGH);
  analogWrite(enableB, speed);
}

void moveLeft() {
  //Serial.println("LEFT");
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, HIGH);
  analogWrite(enableA, speed);
  digitalWrite(motorPin3, HIGH);
  digitalWrite(motorPin4, LOW);
  analogWrite(enableB, speed);
}

void moveRight() {
  //Serial.println("RIGHT");
  digitalWrite(motorPin1, HIGH);
  digitalWrite(motorPin2, LOW);
  analogWrite(enableA, speed);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin4, HIGH);
  analogWrite(enableB, speed);
}

void stopMotors() {
  //Serial.println("STOP");
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
  analogWrite(enableA, 0);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin4, LOW);
  analogWrite(enableB, 0);
}


void setSpeed(int value) {
  speed = map(value, 0, 1023, 0, 255);
  Serial.println("Speed set to: " + String(speed));
}

// Send response back to client
void sendBackEcho(String echo) {
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("");
  client.println("<!DOCTYPE HTML>");
  client.println("<html>");
  client.println(echo);
  client.println("</html>");
}

// Function to check if a string is an integer
bool isInteger(String str) {
  for (unsigned int i = 0; i < str.length(); i++) {
    if (!isDigit(str.charAt(i))) {
      return false;
    }
  }
  return true;
}
