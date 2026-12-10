const int FLEX_PIN  = A0;
const int BUZZER    = 8;
const int RED_LED   = 9;
const int GREEN_LED = 10;

//
const int THRESHOLD = 30;
//
const unsigned long WAIT_MS = 2000;

int baseline = 0;
unsigned long bentSince = 0;
bool bent = false;

int readFlex() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(FLEX_PIN);
    delay(5);
  }
  return sum / 10;
}

void setup() {
  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  Serial.begin(9600);

  // 
  for (int i = 0; i < 10; i++) {
    digitalWrite(GREEN_LED, HIGH);
    delay(250);
    digitalWrite(GREEN_LED, LOW);
    delay(250);
  }
  baseline = readFlex();
}

void loop() {
  int value = readFlex();
  int diff = abs(value - baseline);

  Serial.print("value=");
  Serial.print(value);
  Serial.print("  diff=");
  Serial.println(diff);

  if (diff > THRESHOLD) {
    if (!bent) {
      bent = true;
      bentSince = millis();
    }
  } else {
    bent = false;
  }

  bool alarm = bent && (millis() - bentSince >= WAIT_MS);

  digitalWrite(RED_LED, alarm ? HIGH : LOW);
  digitalWrite(GREEN_LED, alarm ? LOW : HIGH);

  if (alarm) {
    tone(BUZZER, 2000);
  } else {
    noTone(BUZZER);
  }

  delay(100);
}
