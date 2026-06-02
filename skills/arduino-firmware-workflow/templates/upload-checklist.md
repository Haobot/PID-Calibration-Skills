# Arduino PID 调参固件上传检查清单

## 上传前

- [ ] 已确认开发板型号。
- [ ] 已确认开发工具：Arduino IDE、arduino-cli、PlatformIO 或其他。
- [ ] 已确认串口端口。
- [ ] 已确认串口波特率为 `115200` 或已同步修改命令。
- [ ] 已安装舵机库：Uno 使用 `Servo.h`，ESP32 使用 `ESP32Servo`。
- [ ] 已设置小增益和小输出限幅。
- [ ] 已确认机械限位，不会撞机。
- [ ] 已关闭占用串口的 Serial Monitor 或其他程序。

## 编译上传

- [ ] 编译通过。
- [ ] 上传成功。
- [ ] 上传后设备正常复位。
- [ ] 串口开始输出纯数值列。

## arduplot 测试

- [ ] 串口未被其他程序占用。
- [ ] 命令中的端口正确。
- [ ] 命令中的标签数量与串口列数一致。
- [ ] 数据格式为纯数值列，例如 `target current error output`。

示例：

```powershell
arduplot -p COM36 -b 115200 target current error output
```
