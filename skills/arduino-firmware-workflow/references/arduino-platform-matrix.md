# Arduino 平台差异参考

## Arduino Uno / Nano / Mega

- 芯片：ATmega328P (Uno/Nano) / ATmega2560 (Mega)。
- 舵机库：`Servo.h`。
- 串口：`Serial`，波特率建议 `115200`。
- PWM 引脚：Uno/Nano 为 3、5、6、9、10、11；Mega 更多。
- 内存：2 KB SRAM (Uno/Nano)，8 KB (Mega)，避免大量串口输出文本。
- 控制周期：20 ms 或更长适合初期调试。
- 上传方式：Arduino IDE 或 `arduino-cli`。

## ESP32 / ESP32-S3

- 芯片：Xtensa 双核，240 MHz。
- 舵机库：推荐 `ESP32Servo`。
- 串口：`Serial`，波特率建议 `115200`。
- GPIO 限制：部分引脚启动时不能拉低，需查数据手册。
- 串口端口：Windows 上端口名可能每次插拔变化。
- 上传方式：Arduino IDE、arduino-cli 或 PlatformIO。
- 控制周期：可更短，但初期建议仍从 20 ms 验证。

## 关键差异对比

| 项目 | Uno/Nano | ESP32/ESP32-S3 |
|---|---|---|
| 舵机库 | `Servo.h` | `ESP32Servo` |
| 串口缓冲 | 较小，避免冗长输出 | 较大 |
| 浮点性能 | 较慢，避免密集计算 | 较快 |
| 多任务 | 不支持 | 支持 FreeRTOS，但初期不建议引入 |
| 上传后串口 | 稳定 | 可能需要重新插拔确认端口 |

## 编译上传工具选择

- Arduino IDE：图形界面，适合初学者。
- arduino-cli：命令行，适合自动化。
- PlatformIO：集成在 VSCode，适合项目管理。
- 选择依据：用户习惯和项目复杂度，不要强推某种方式。
