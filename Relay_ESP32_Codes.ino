#define relay1 5     // Define pin of the relay

void setup() {
  // put your setup code here, to run once:
  pinMode(relay1, OUTPUT);  // Setting the Pin to output signal
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(relay1, LOW);  //Writing the value "Low" to the PIN
  delay(1000);
  digitalWrite(relay1, HIGH); //Writing value "HIGH" to the PIN
  delay(1000);
}
