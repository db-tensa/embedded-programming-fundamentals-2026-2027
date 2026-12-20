
// Init pins ESP32
const int TRIG = 5,
          ECHO = 17,
          LED = 33;

void setup(){
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT); // TRIG as out
  pinMode(ECHO, INPUT); // ECHO as input
  pinMode(LED, OUTPUT); }

  void loop() {
  
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  
  digitalWrite(TRIG, LOW);
  
  long dur = pulseIn(ECHO, HIGH, 30000);
  float cm = dur * 0.0343f / 2.0f;
  digitalWrite(LED, (cm > 0 && cm < 20) ? HIGH : LOW);
  Serial.printf("Dist: %.1f cm -> %s\n", cm, cm < 20 ? "ALERTA <20cm" : (cm <= 100 ? "SEGURO 20-100cm" : "ALERTA >100cm"));
  
  delay(250);
}
