# Arduino PID 调参 Skills

[English](README.md)

这是一个面向 Arduino 和 ESP32 PID/PD 参数调试的 Claude Code skills 集合。它可以帮助用户选择合适的控制环、检查负反馈逻辑、编译并上传固件、安装并运行 `arduplot`，并根据串口曲线调试 PID 参数。

默认示例是舵机云台 PD 调参，但同一流程也适用于位置环、速度环、电流环、温度控制和串级控制系统。

## 功能特性

- 选择合适的控制策略：位置环、速度环、电流环、串级控制、PI、PD 或 PID。
- 在调参前检查 PID 负反馈方向。
- 指导 Arduino Uno、Nano、Mega、ESP32、ESP32-S3 固件上传流程。
- 通过 PyPI 安装并配置 `arduplot`。
- 规范 Arduino 串口输出，使其兼容 `arduplot`。
- 根据曲线判断 `Kp`、`Kd`、`Ki` 应该增大、减小还是保持不变。
- 提供舵机云台 PD 示例、调参记录表和上传检查清单。

## 核心流程

```text
理解控制目标
→ 选择控制环和控制律
→ 检查负反馈方向
→ 编译上传 Arduino 固件
→ 安装并运行 arduplot
→ 根据曲线调 P、D、I
```

调参口诀：

```text
先看方向，再调 P；
P 定力度，D 管刹车；
PD 足够，I 消静差；
P 大低频晃，D 大高频抖，I 大慢慢飘。
```

## Skills 列表

| Skill | 用途 |
|---|---|
| `pid-control-intake` | 了解控制对象和目标，选择位置环、速度环、电流环、串级控制或其他方案。 |
| `pid-feedback-audit` | 检查 PID/PD 负反馈方向、误差符号、执行器方向和输出限幅。 |
| `arduino-firmware-workflow` | 指导固件编译上传、板卡选择、串口设置和舵机库选择。 |
| `arduplot-setup` | 安装 `arduplot`，配置标签、`plotcfg.json`、COM 端口和串口数据格式。 |
| `pid-plot-tuning` | 解读 `arduplot` 曲线，判断 `Kp`、`Kd`、`Ki` 是否需要调整。 |

## 仓库结构

```text
.
├── README.md
├── README.zh-CN.md
├── ArduFlux.json
├── Ref/
├── Src/
│   └── TestMath/
│       └── TestMath.ino
└── skills/
    ├── pid-control-intake/
    │   └── SKILL.md
    ├── pid-feedback-audit/
    │   ├── SKILL.md
    │   └── examples/
    ├── arduino-firmware-workflow/
    │   ├── SKILL.md
    │   └── templates/
    ├── arduplot-setup/
    │   ├── SKILL.md
    │   └── templates/
    └── pid-plot-tuning/
        ├── SKILL.md
        ├── examples/
        └── templates/
```

## 快速开始

### 1. 选择控制环

当控制目标不清晰时，先使用 `pid-control-intake`。

典型结论：

- 舵机云台角度跟踪：位置环，优先 PD。
- 直流电机转速控制：速度环，通常 PI 或 PID。
- 电机电流或力矩控制：电流环，通常 PI。
- 高惯量位置控制：位置外环 + 速度内环。
- 温度控制：PI 或 PID，D 项谨慎使用。

### 2. 检查负反馈

调任何参数之前，先使用 `pid-feedback-audit`。

闭环必须满足：

```text
扰动使 error 增大
→ controller output 改变
→ 执行器推动 current 靠近 target
→ error 减小
```

如果执行器把系统推得离目标更远，立即停止调参，先修正符号或执行器方向。

### 3. 上传固件

使用 `arduino-firmware-workflow` 确认：

- 板卡：Uno、Nano、Mega、ESP32、ESP32-S3 或其他。
- 工具链：Arduino IDE、`arduino-cli`、PlatformIO 或 VSCode 插件。
- 串口端口和波特率。
- 舵机库：AVR 板卡通常用 `Servo.h`，ESP32 通常用 `ESP32Servo`。

`arduino-cli` 示例：

```bash
arduino-cli compile --fqbn <FQBN> <SKETCH_DIR>
arduino-cli upload -p <PORT> --fqbn <FQBN> <SKETCH_DIR>
```

### 4. 安装并运行 arduplot

检查是否已安装：

```bash
python -m pip show arduplot
arduplot --help
```

如未安装：

```bash
python -m pip install --user arduplot
```

运行串口绘图：

```powershell
arduplot -p COM36 -b 115200 target current error output
```

### 5. 根据曲线调参

使用 `pid-plot-tuning`，并严格按顺序调参：

1. 确认负反馈方向。
2. 设置 `Ki = 0`、`Kd = 0`。
3. 从小 `Kp` 开始增大。
4. 出现轻微低频振荡后回退 `Kp`。
5. 增加小 `Kd` 抑制过冲。
6. 只有 PD 稳定后仍有静差，才加入小 `Ki`。

## arduplot 串口格式

`arduplot` 需要空白分隔的纯数值列。曲线标签应通过命令行参数或 `plotcfg.json` 提供，不要打印在 Arduino 串口数据中。

正确：

```text
90.000 87.500 2.500 1.250
90.000 88.100 1.900 0.900
```

错误：

```text
Target:90 Current:87.5 Error:2.5 Output:1.25
sin:-0.413,cos:-0.911
```

Arduino 输出示例：

```cpp
Serial.print(target, 3);
Serial.print(' ');
Serial.print(current, 3);
Serial.print(' ');
Serial.print(error, 3);
Serial.print(' ');
Serial.println(output, 3);
```

## 舵机云台 PD 调参

舵机云台优先从 PD 开始，而不是直接上完整 PID：

- `P` 把云台拉向目标角度。
- `D` 提供刹车作用，减少过冲。
- `I` 只在存在持续静差时加入，并且必须积分限幅。

推荐绘图列：

```text
target current error output
```

推荐命令：

```powershell
arduplot -p COM36 -b 115200 target current error output
```

## 安全提示

- 调参前必须先验证负反馈方向。
- 从小增益和保守输出限幅开始。
- 避免舵机或电机机构撞到机械限位。
- 控制开始后如果 error 变大，立即停止。
- Arduino Serial Monitor 和 `arduplot` 不能同时占用同一串口。

## 贡献

欢迎贡献。请保持每个 skill 职责单一，Arduino 示例保持最小可读，并保留 `arduplot` 所需的纯数值串口格式。

## 许可证

当前尚未指定许可证。公开分发或复用前，请先添加许可证文件。
