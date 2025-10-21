#include <WiFi.h>
#include <WiFiUdp.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================== WiFi Settings ==================
const char* ssid     = "Niloy";
const char* password = "Niloy12345";

// ================== UDP Settings ==================
WiFiUDP Udp;
unsigned int localUdpPort = 12345;  
char incomingPacket[255];          

// ================== Motor Driver Pins ==================
#define ENA 4   // Left motor PWM
#define IN1 16
#define IN2 17
#define ENB 5   // Right motor PWM
#define IN3 18
#define IN4 19

// ================== Servo Driver (PCA9685) ==================
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40); // Default I2C address
#define SERVO_GRIP 0     // Channel 0
#define SERVO_ROTATE 4   // Channel 4

// Servo ranges
#define GRIP_CLOSE 90
#define GRIP_OPEN 120
#define ROTATE_LEFT 175
#define ROTATE_CENTER 130
#define ROTATE_RIGHT 85

// ================== OLED ==================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ================== Setup ==================
void setup() {
  Serial.begin(115200);

  // Motor pins
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // I2C devices (OLED + PCA9685 share SDA=8, SCL=9)
  Wire.begin(8, 9);

  // Init PCA9685
  pwm.begin();
  pwm.setPWMFreq(50); // Standard servo frequency

  // Init OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 20);
  display.println("My Robot");
  display.display();
  delay(3000);

  // Connect WiFi
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Connecting WiFi...");
  display.display();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  // Show IP and port
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("IP: ");
  display.println(WiFi.localIP());
  display.print("Port: ");
  display.println(localUdpPort);
  display.display();

  // Start UDP
  Udp.begin(localUdpPort);
  Serial.printf("Listening on port %d\n", localUdpPort);

  // Center servos
  setServoAngle(SERVO_GRIP, GRIP_CLOSE);
  setServoAngle(SERVO_ROTATE, ROTATE_CENTER);
  delay(500);
}

// ================== Loop ==================
void loop() {
  int packetSize = Udp.parsePacket();
  if (packetSize) {
    int len = Udp.read(incomingPacket, 255);
    if (len > 0) incomingPacket[len] = 0;

    Serial.printf("Received: %s\n", incomingPacket);

    char* command = strtok(incomingPacket, ",");
    if (command) {
      handleCommand(command);
    }
  }
}

// ================== Motor Control ==================
void forward() {
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  showStatus("Forward");
}

void backward() {
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  showStatus("Backward");
}

void turnLeft() {
  analogWrite(ENA, 150);
  analogWrite(ENB, 200);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  showStatus("Turn Left");
}

void turnRight() {
  analogWrite(ENA, 200);
  analogWrite(ENB, 150);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  showStatus("Turn Right");
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  showStatus("Stop");
}

// ================== Servo Control ==================
void setServoAngle(uint8_t channel, int angle) {
  int pulselen = map(angle, 0, 180, 102, 512); // For PCA9685 50Hz
  pwm.setPWM(channel, 0, pulselen);
}

void gripOpen() {
  setServoAngle(SERVO_GRIP, GRIP_OPEN);
  showStatus("Grip Open");
}

void gripClose() {
  setServoAngle(SERVO_GRIP, GRIP_CLOSE);
  showStatus("Grip Close");
}

void rotateLeft() {
  setServoAngle(SERVO_ROTATE, ROTATE_LEFT);
  showStatus("Rotate Left");
}

void rotateCenter() {
  setServoAngle(SERVO_ROTATE, ROTATE_CENTER);
  showStatus("Rotate Center");
}

void rotateRight() {
  setServoAngle(SERVO_ROTATE, ROTATE_RIGHT);
  showStatus("Rotate Right");
}

// ================== Command Handler ==================
void handleCommand(String cmd) {
  if (cmd == "f") forward();
  else if (cmd == "b") backward();
  else if (cmd == "l") turnLeft();
  else if (cmd == "r") turnRight();
  else if (cmd == "s") stopMotors();
  else if (cmd == "o") gripOpen();
  else if (cmd == "c") gripClose();
  else if (cmd == "x") rotateLeft();
  else if (cmd == "y") rotateCenter();
  else if (cmd == "z") rotateRight();
}

// ================== OLED Status ==================
void showStatus(const char* status) {
  display.fillRect(0, 40, 128, 24, BLACK); // clear bottom area
  display.setCursor(0, 40);
  display.setTextSize(1);
  display.print("Status: ");
  display.println(status);
  display.display();
}
