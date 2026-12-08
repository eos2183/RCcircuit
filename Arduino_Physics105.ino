const int analogPin = A0;

const float R_OHMS = 10000.0;
const float C_FARAD = 0.000100;

const int ADC_MAX_VALUE = 1023;

const int TAU_RAW = 647;
const int FULL_RAW = 1022;

const int START_RAW = 20;
const int DISCHARGED_RAW = 10;

const unsigned long PRINT_INTERVAL_US = 10000;

bool measuring = false;
bool tauMeasured = false;
bool fullMeasured = false;

unsigned long startTime = 0;
unsigned long lastPrintTime = 0;

void setup() {
  Serial.begin(115200);

  float tauTheory = R_OHMS * C_FARAD;

  Serial.println("RC Time Constant Auto Meter");
  Serial.print("R_ohms=");
  Serial.println(R_OHMS);
  Serial.print("C_farads=");
  Serial.println(C_FARAD, 8);
  Serial.print("tau_theory_seconds=");
  Serial.println(tauTheory, 6);
  Serial.println("time_s,raw,voltage,event");
}

void loop() {
  int raw = analogRead(analogPin);
  float voltage = raw * 5.0 / 1023.0;

  if (!measuring && raw <= DISCHARGED_RAW) {
    tauMeasured = false;
    fullMeasured = false;
  }

  if (!measuring && raw > START_RAW) {
    measuring = true;
    startTime = micros();
    lastPrintTime = startTime;

    Serial.print("0.000000,");
    Serial.print(raw);
    Serial.print(",");
    Serial.print(voltage, 3);
    Serial.println(",START");
  }

  if (measuring) {
    unsigned long nowTime = micros();
    float elapsedSec = (nowTime - startTime) / 1000000.0;

    if (nowTime - lastPrintTime >= PRINT_INTERVAL_US) {
      lastPrintTime = nowTime;

      Serial.print(elapsedSec, 6);
      Serial.print(",");
      Serial.print(raw);
      Serial.print(",");
      Serial.print(voltage, 3);
      Serial.println(",DATA");
    }

    if (!tauMeasured && raw >= TAU_RAW) {
      tauMeasured = true;

      float tauExp = elapsedSec;
      float tauTheory = R_OHMS * C_FARAD;
      float errorRate = ((tauExp - tauTheory) / tauTheory) * 100.0;

      if (errorRate < 0) {
        errorRate = -errorRate;
      }

      Serial.print(elapsedSec, 6);
      Serial.print(",");
      Serial.print(raw);
      Serial.print(",");
      Serial.print(voltage, 3);
      Serial.println(",TAU_63_2");

      Serial.print("tau_exp_seconds=");
      Serial.println(tauExp, 6);
      Serial.print("tau_theory_seconds=");
      Serial.println(tauTheory, 6);
      Serial.print("error_percent=");
      Serial.println(errorRate, 2);
    }

    if (!fullMeasured && raw >= FULL_RAW) {
      fullMeasured = true;

      Serial.print(elapsedSec, 6);
      Serial.print(",");
      Serial.print(raw);
      Serial.print(",");
      Serial.print(voltage, 3);
      Serial.println(",FULL_99_9");

      Serial.print("full_99_9_time_seconds=");
      Serial.println(elapsedSec, 6);
      Serial.println("END");

      measuring = false;
    }
  }
}
