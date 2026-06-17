// EMG Controlled Wheelchair Simulation
// Potentiometer = Muscle Sensor | LEDs = Wheelchair Motors

const int emgPin = A0;       // Potentiometer (Simulated EMG Sensor)
const int trigPin = 9;       // Ultrasonic Sensor Trig
const int echoPin = 10;      // Ultrasonic Sensor Echo

// Motor Output Pins (Representing Left and Right Wheelchair Motors)
const int motorLeft = 3;   
const int motorRight = 5;  

const int EMG_THRESHOLD = 600;    // Signal strength needed to move
const int SAFE_DISTANCE = 40;     // Obstacle stop distance in cm

void setup() {
  pinMode(motorLeft, OUTPUT);
  pinMode(motorRight, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  Serial.begin(9600);
  Serial.println("EMG Wheelchair System Active.");
}

void loop() {
  // 1. Read Simulated EMG Value (0 to 1023)
  int emgValue = analogRead(emgPin);
  
  // 2. Read Ultrasonic Distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;
  
  // Print status to Serial Monitor
  Serial.print("EMG Signal: ");
  Serial.print(emgValue);
  Serial.print(" | Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // 3. Control Decision
  if (distance > 0 && distance < SAFE_DISTANCE) {
    // Safety Brake Override
    digitalWrite(motorLeft, LOW);
    digitalWrite(motorRight, LOW);
    Serial.println("STATUS: EMERGENCY STOP (Obstacle Ahead!)");
  } 
  else if (emgValue >= EMG_THRESHOLD) {
    // Muscle flexed -> Move Wheelchair Forward
    digitalWrite(motorLeft, HIGH);
    digitalWrite(motorRight, HIGH);
    Serial.println("STATUS: Moving Forward (Muscle Flexed)");
  } 
  else {
    // Muscle relaxed -> Stop Wheelchair
    digitalWrite(motorLeft, LOW);
    digitalWrite(motorRight, LOW);
    Serial.println("STATUS: Stopped (Muscle Relaxed)");
  }

  delay(200); 
}

