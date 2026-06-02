const unsigned long sampleIntervalMs = 20;
const float phaseStep = 0.05;

unsigned long lastSampleAtMs = 0;
float phase = 0.0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  const unsigned long nowMs = millis();

  if (nowMs - lastSampleAtMs < sampleIntervalMs) {
    return;
  }

  lastSampleAtMs = nowMs;

  const float sineValue = sin(phase);
  const float cosineValue = cos(phase);

  Serial.print(sineValue, 3);
  Serial.print(' ');
  Serial.println(cosineValue, 3);

  phase += phaseStep;
  if (phase >= TWO_PI) {
    phase -= TWO_PI;
  }
}
