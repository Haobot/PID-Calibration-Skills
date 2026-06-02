---
name: arduino-firmware-workflow
description: Use when helping users compile, upload, and monitor Arduino or ESP32 firmware for PID or PD tuning, including board selection, COM port selection, baud rate, Arduino IDE, arduino-cli, PlatformIO, and servo library choices.
---

# Arduino 固件编译上传工作流

## When to use

当用户需要把 PID/PD 调参固件编译、上传到 Arduino Uno、Nano、Mega、ESP32、ESP32-S3 或类似开发板时，使用本 skill。

## 先确认信息

不要直接假设板卡和端口。即使项目中有 `ArduFlux.json`，也只能作为参考。

必须确认：

1. 开发板型号：Uno、Nano、Mega、ESP32、ESP32-S3 或其他。
2. 开发工具：Arduino IDE、arduino-cli、PlatformIO、VSCode 插件或其他。
3. 串口端口：Windows 常见为 `COM36` 这类名称。
4. 波特率：本项目默认建议 `115200`。
5. 舵机库：Uno 常用 `Servo.h`，ESP32 常用 `ESP32Servo`。
6. 是否需要上传后立刻打开 arduplot。

## Uno / Nano / Mega 注意事项

- 优先使用 `Servo.h`。
- 注意定时器资源和 PWM 引脚冲突。
- SRAM 较小，不要输出过多调试文本。
- 控制周期不宜过高，先用 20 ms 或更慢周期验证。

## ESP32 / ESP32-S3 注意事项

- 舵机优先使用 `ESP32Servo`。
- 避免使用启动相关或受限 GPIO。
- 串口端口可能在复位后变化。
- 初期不要引入多任务复杂度，先用固定周期 `loop()` 验证控制逻辑。

## 编译上传模板

### Arduino IDE

1. 选择正确板卡。
2. 选择正确端口。
3. 安装所需库。
4. 编译。
5. 上传。
6. 关闭 Serial Monitor，再启动 arduplot；同一串口不能被两个程序同时占用。

### arduino-cli

```bash
arduino-cli compile --fqbn <FQBN> <SKETCH_DIR>
arduino-cli upload -p <PORT> --fqbn <FQBN> <SKETCH_DIR>
```

### PlatformIO

```bash
pio run
pio run --target upload
pio device monitor
```

如果要使用 arduplot，先关闭 `pio device monitor`，再运行：

```powershell
arduplot -p <PORT> -b 115200 target current error output
```

## 与当前项目配置的关系

`ArduFlux.json` 当前记录过 ESP32-S3、`COM36`、`115200`，但这只是当前项目状态。回复用户时必须先确认实际硬件。

## Reference sources

- `C:/Dev/DDC/PID-Calibration-Skills/ArduFlux.json`
- `C:/Dev/DDC/PID-Calibration-Skills/Ref/Skills-PID-Calib-Harry.md`
