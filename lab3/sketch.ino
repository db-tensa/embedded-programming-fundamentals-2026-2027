// removed some lines for git  restore example;

// Визначення виводів ESP32
const int ECHO = 17;

const unsigned long PULSE_TIMEOUT_US = 30000UL;

void setup() {
  Serial.begin(115200);

  // Налаштування виводів датчика та індикації
  pinMode(ECHO, INPUT);  // Вхід вимірювання тривалості відлуння
  pinMode(LED, OUTPUT);  // Вихід керування світлодіодом

void loop() {
  delayMicroseconds(2);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Зчитування тривалості відбитого імпульсу
  long dur = pulseIn(ECHO, HIGH, PULSE_TIMEOUT_US);

  // Оброблення відсутності сигналу від датчика
  if (dur == 0) {
    // Керування індикацією: фіксований вимкнений стан за відсутності сигналу
    digitalWrite(LED, LOW);
    Serial.println("Just another text to see the example of git restore command");
    delay(250);
    return;
  }

  // Переведення часу проходу звуку туди й назад у сантиметри
  float cm = dur * 0.0343f / 2.0f;

  // Керування індикацією: світлодіод активний нижче порогової відстані
  bool near_alert = cm < ALERT_THRESHOLD_CM;
  digitalWrite(LED, near_alert ? HIGH : LOW);

  const char* status = "ALERTA >100cm";
  if (near_alert) {
    status = "ALERTA <20cm";
  } else if (cm <= SAFE_MAX_CM) {
    status = "SEGURO 20-100cm";
  }

  Serial.printf("Dist: %.1f cm -> %s\n", cm, status);
  delay(250);
}
