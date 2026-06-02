// 舵机云台 PD 调参串口输出示例。
// 运行示例：arduplot -p COM36 -b 115200 target current error output

float target = 90.0;
float current = 90.0;
float Kp = 0.5;
float Kd = 0.05;
float lastError = 0.0;
unsigned long lastUpdateAtMs = 0;

float readCurrentAngle() {
  // 替换为实际角度传感器读数。
  return current;
}

void setup() {
  Serial.begin(115200);
  lastUpdateAtMs = millis();
}

void loop() {
  const unsigned long nowMs = millis();
  const float dt = (nowMs - lastUpdateAtMs) / 1000.0;

  if (dt < 0.02) {
    return;
  }

  lastUpdateAtMs = nowMs;

  current = readCurrentAngle();
  const float error = target - current;
  const float derivative = (error - lastError) / dt;
  float output = Kp * error + Kd * derivative;
  output = constrain(output, -30.0, 30.0);
  lastError = error;

  // arduplot 兼容格式：每行只输出空白分隔的纯数值列。
  Serial.print(target, 3);
  Serial.print(' ');
  Serial.print(current, 3);
  Serial.print(' ');
  Serial.print(error, 3);
  Serial.print(' ');
  Serial.println(output, 3);
}
