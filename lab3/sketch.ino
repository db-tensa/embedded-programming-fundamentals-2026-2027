// Визначення виводів ESP32
const int TRIG = 5;
const int ECHO = 17;
const int LED = 33;

// Порогові відстані та таймаут очікування відлуння
const float ALERT_THRESHOLD_CM = 20.0f;
const float SAFE_MAX_CM = 100.0f;
const unsigned long PULSE_TIMEOUT_US = 30000UL;

void setup() {
  Serial.begin(115200);

  // Налаштування виводів датчика та індикації
  pinMode(TRIG, OUTPUT); // Вихід формування імпульсу запуску
  pinMode(ECHO, INPUT);  // Вхід вимірювання тривалості відлуння
  pinMode(LED, OUTPUT);  // Вихід керування світлодіодом
}

void loop() {
  // Вимірювання відстані: формування імпульсу тривалістю 10 мкс
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Зчитування тривалості відбитого імпульсу
  long dur = pulseIn(ECHO, HIGH, PULSE_TIMEOUT_US);

  // Оброблення відсутності сигналу від датчика
  if (dur == 0) {
    // Керування індикацією: фіксований вимкнений стан за відсутності сигналу
    digitalWrite(LED, LOW);
    Serial.println("Dist: N/A -> NO SIGNAL");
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
