// --- JERRY 3: BLUETOOTH MUSCLE CODE ---

// --- 1. PIN DEFINITIONS ---
// Laser Pin (Optional - acts as status light)
#define LASER_PIN 40

// Motor A Connections (Right Side)
// Check your L298N wiring: ENA -> Pin 10, IN1 -> Pin 22, IN2 -> Pin 24
int enA = 10; 
int in1 = 22; 
int in2 = 24;

// Motor B Connections (Left Side)
// Check your L298N wiring: ENB -> Pin 11, IN3 -> Pin 26, IN4 -> Pin 28
int enB = 11; 
int in3 = 26; 
int in4 = 28;

// --- 2. SETTINGS ---
// Speed ranges from 0 (Stop) to 255 (Max)
int driveSpeed = 200;  // Fast enough to move, slow enough to control
int turnSpeed = 255;   // Max power for turns to overcome friction

// --- 3. VARIABLES ---
unsigned long lastCommandTime = 0; // For safety auto-stop

void setup() {
  // Laser Setup
  pinMode(LASER_PIN, OUTPUT);
  digitalWrite(LASER_PIN, HIGH); // Laser ON means "I'm Awake"
  
  // Motor Setup
  pinMode(enA, OUTPUT); pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);
  
  // Communication Setup
  Serial.begin(9600);      // For Laptop Debugging (USB)
  Serial1.begin(115200);   // For ESP32 Bluetooth (Pins 18/19)
  
  Serial.println("JERRY 3 BLUETOOTH READY.");
}

void loop() {
  // Check if ESP32 sent a command
  if (Serial1.available()) {
    char cmd = Serial1.read();
    lastCommandTime = millis(); // Reset the safety timer
    
    // Debug to Laptop
    Serial.print("Command: ");
    Serial.println(cmd);

    // --- COMMAND LOGIC ---
    if (cmd == 'F') { 
      moveForward(); 
    }
    else if (cmd == 'B') { 
      moveBackward(); 
    }
    else if (cmd == 'L') { 
      turnLeft(); 
    }
    else if (cmd == 'R') { 
      turnRight(); 
    }
    else if (cmd == 'S') { 
      stopCar(); 
    }
    // Extra: Horn or Special Action (Optional)
    else if (cmd == 'V' || cmd == 'X') {
       digitalWrite(LASER_PIN, LOW); delay(100); 
       digitalWrite(LASER_PIN, HIGH); delay(100);
    }
  }

  // --- SAFETY FEATURE ---
  // If connection is lost or phone crashes, stop after 1 second of silence.
  if (millis() - lastCommandTime > 1000) {
    stopCar();
  }
}

// --- MOVEMENT FUNCTIONS ---

void moveForward() {
  // Motor A Forward
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  analogWrite(enA, driveSpeed);
  
  // Motor B Forward
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
  analogWrite(enB, driveSpeed);
}

void moveBackward() {
  // Motor A Backward
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  analogWrite(enA, driveSpeed);
  
  // Motor B Backward
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
  analogWrite(enB, driveSpeed);
}

void turnLeft() {
  // Left side back, Right side forward
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);  // Right FWD
  analogWrite(enA, turnSpeed);
  
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);  // Left BACK
  analogWrite(enB, turnSpeed);
}

void turnRight() {
  // Right side back, Left side forward
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);  // Right BACK
  analogWrite(enA, turnSpeed);
  
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);  // Left FWD
  analogWrite(enB, turnSpeed);
}

void stopCar() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
  analogWrite(enA, 0); analogWrite(enB, 0);
}