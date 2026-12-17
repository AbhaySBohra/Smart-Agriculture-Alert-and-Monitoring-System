#define PIR_PIN 5   // You can change this to any suitable GPIO (e.g., 5)

void setup() {
  Serial.begin(115200);     // Set baud rate
  pinMode(PIR_PIN, INPUT);  // PIR as input

  Serial.println("PIR Sensor Test Started...");
}

void loop() {
  int motion = digitalRead(PIR_PIN);

  if (motion == HIGH) {
    Serial.println("Motion Detected");
  } else {
    Serial.println("No Motion");
  }

  delay(1000);  // Read every 1 second
}