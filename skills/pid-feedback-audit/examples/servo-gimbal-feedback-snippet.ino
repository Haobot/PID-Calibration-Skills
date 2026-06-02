// 舵机云台负反馈检查片段。
// 该片段用于说明方向检查，不是完整工程。

#include <Servo.h>

Servo panServo;

const int servoPin = 9;
const float targetAngle = 90.0;
const float centerAngle = 90.0;
const float Kp = 0.2;
const float outputLimit = 20.0;

float readCurrentAngle() {
  // 替换为实际传感器读数，例如电位器、编码器或 IMU 角度。
  return 90.0;
}

void setup() {
  Serial.begin(115200);
  panServo.attach(servoPin);
  panServo.write(centerAngle);
}

void loop() {
  const float currentAngle = readCurrentAngle();
  const float error = targetAngle - currentAngle;
  float output = Kp * error;
  output = constrain(output, -outputLimit, outputLimit);

  // 如果手动扰动后舵机把误差推得更大，请把下一行改为 centerAngle - output。
  const float servoCommand = constrain(centerAngle + output, 0.0, 180.0);
  panServo.write(servoCommand);

  // arduplot 兼容格式：target current error output。
  Serial.print(targetAngle, 3);
  Serial.print(' ');
  Serial.print(currentAngle, 3);
  Serial.print(' ');
  Serial.print(error, 3);
  Serial.print(' ');
  Serial.println(output, 3);

  delay(20);
}
