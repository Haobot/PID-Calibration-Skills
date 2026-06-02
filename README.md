# Arduino PID/PD 调参 Skills

本项目提供一组面向 Arduino/ESP32 PID 参数调试的 Claude skills。默认示例是舵机云台 PD 调参，同时也覆盖位置环、速度环、电流环、温度环和串级控制等常见闭环场景。

## 目标

这些 skills 用于帮助用户按正确顺序完成闭环控制调试：

```text
理解控制目标
→ 选择控制环和控制律
→ 检查负反馈方向
→ 编译上传 Arduino 固件
→ 安装并运行 arduplot
→ 根据曲线调 P、D、I
```

核心原则：

```text
先看方向，再调 P；
P 定力度，D 管刹车；
PD 足够，I 消静差；
P 大低频晃，D 大高频抖，I 大慢慢飘。
```

## Skills 列表

| Skill | 用途 |
|---|---|
| `pid-control-intake` | 了解控制对象和目标，匹配位置环、速度环、电流环、串级控制或其他方案 |
| `pid-feedback-audit` | 检查 PID/PD 负反馈极性、误差符号、输出方向和限幅 |
| `arduino-firmware-workflow` | 指导 Arduino Uno、ESP32、ESP32-S3 等平台编译、上传和串口监视 |
| `arduplot-setup` | 安装 arduplot，配置串口绘图命令、标签和 `plotcfg.json` |
| `pid-plot-tuning` | 根据 arduplot 曲线诊断 Kp、Kd、Ki 是否合适 |

## 推荐使用顺序

### 1. 明确控制方案

先使用 `pid-control-intake`：

- 控制对象是什么？
- 目标量是什么？
- 反馈量来自哪个传感器？
- 输出控制什么执行器？
- 是否需要零静差？

舵机云台角度跟踪通常推荐：位置环 + PD。

### 2. 检查负反馈

再使用 `pid-feedback-audit`：

```text
扰动使 error 增大
→ controller output 应推动执行器抵抗扰动
→ current 应靠近 target
→ error 应减小
```

如果方向错误，先修正误差符号、输出符号或舵机映射，不要继续调 PID。

### 3. 编译上传固件

使用 `arduino-firmware-workflow` 确认：

- 板卡：Uno、Nano、Mega、ESP32、ESP32-S3 或其他。
- 工具链：Arduino IDE、arduino-cli、PlatformIO 或 VSCode 插件。
- 串口端口和波特率。
- 舵机库：`Servo.h` 或 `ESP32Servo`。

### 4. 安装并运行 arduplot

使用 `arduplot-setup` 检查或安装：

```bash
python -m pip show arduplot
python -m pip install --user arduplot
arduplot --help
```

串口绘图示例：

```powershell
arduplot -p COM36 -b 115200 target current error output
```

### 5. 根据曲线调参

使用 `pid-plot-tuning`：

1. 确认负反馈方向。
2. `Ki = 0`，`Kd = 0`。
3. 从小 `Kp` 开始增大。
4. 出现轻微低频振荡后回退 `Kp`。
5. 增加小 `Kd` 抑制过冲。
6. 只有稳定后仍有静差，才加入小 `Ki`。

## arduplot 串口格式

arduplot 需要每行空白分隔的纯数值列：

```text
90.000 87.500 2.500 1.250
90.000 88.100 1.900 0.900
```

不要在 Arduino 串口数据中输出标签、单位或逗号。曲线标签通过命令行或 `plotcfg.json` 提供。

正确 Arduino 输出示例：

```cpp
Serial.print(target, 3);
Serial.print(' ');
Serial.print(current, 3);
Serial.print(' ');
Serial.print(error, 3);
Serial.print(' ');
Serial.println(output, 3);
```

## 目录结构

```text
skills/
├── pid-control-intake/
├── pid-feedback-audit/
├── arduino-firmware-workflow/
├── arduplot-setup/
└── pid-plot-tuning/
```

每个 skill 都包含独立的 `SKILL.md`。部分 skill 还包含：

- `references/`：提炼后的参考规则。
- `templates/`：命令或记录模板。
- `examples/`：Arduino 示例片段。

## 参考资料

- `Ref/Skills-PID-Calib-Harry.md`
- `Ref/Skills-PID-Calib-Rockets.md`
- `Ref/arduplot-Pypi.md`
- `Src/TestMath/TestMath.ino`
