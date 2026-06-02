---
name: pid-plot-tuning
description: Use when interpreting arduplot or serial plotter curves for PID or PD tuning, especially servo gimbal PD tuning, and deciding whether Kp, Kd, or Ki should be increased, reduced, or left unchanged.
---

# 基于曲线的 PID/PD 调参指导

## When to use

当用户提供 arduplot 曲线、串口数据、控制现象，或询问 Kp/Kd/Ki 是否合适时，使用本 skill。

## 固定调参顺序

不要跳步：

```text
1. 确认负反馈方向。
2. 设置 Ki = 0。
3. 设置 Kd = 0。
4. 从小 Kp 开始增大。
5. 出现轻微低频振荡后回退 Kp。
6. 增加小 Kd 抑制过冲。
7. 只有稳定后仍有静差，才加入小 Ki。
```

## 舵机云台默认策略

舵机云台优先 PD：

- `P` 提供跟踪力度。
- `D` 提供刹车，减少过冲。
- `I` 只处理摩擦、重力、装配偏差导致的静差。

如果用户没有明确静差需求，不要主动加入 I。

## 曲线诊断表

| 现象 | 可能原因 | 建议动作 |
|---|---|---|
| 响应慢，error 下降很慢 | Kp 太小 | 增大 Kp |
| 低频来回摆动 | Kp 太大 | 降低 Kp 约 20% |
| 过冲明显但能回稳 | D 不足 | 小幅增加 Kd |
| 高频抖动、舵机嗡嗡响 | Kd 太大或传感器噪声大 | 降低 Kd，必要时滤波 |
| 稳定后长期偏离目标 | 静差或机械偏置 | PD 稳定后加入极小 Ki 或做机械补偿 |
| 大超调且恢复慢 | Ki 太大或积分饱和 | 降低 Ki，增加积分限幅或重置积分 |
| 一启动就推远目标 | 负反馈方向错误 | 停止调参，检查误差符号和输出方向 |
| 输出长期打满 | 增益过高或输出能力不足 | 限幅并重新从小参数开始 |

## 推荐串口列

用于 arduplot 时，每行输出纯数值：

```text
target current error output
```

可选扩展列：

```text
target current error output pTerm dTerm iTerm
```

对应命令：

```powershell
arduplot -p COM36 -b 115200 target current error output
```

## 调参记录要求

每次只改一个参数，并记录：

- 板卡与控制周期。
- Kp、Ki、Kd。
- 超调量。
- 稳定时间。
- 稳态误差。
- 曲线现象。
- 下一步动作。

## 输出建议格式

给用户调参建议时，用以下结构：

```text
判断：<当前曲线主要问题>
依据：<来自 target/current/error/output 的现象>
下一步：<只调整一个参数>
安全限制：<输出限幅、机械限位、是否需要停机>
记录：<本轮应记录的指标>
```

## Reference sources

- `C:/Dev/DDC/PID-Calibration-Skills/Ref/Skills-PID-Calib-Harry.md`
- `C:/Dev/DDC/PID-Calibration-Skills/Ref/Skills-PID-Calib-Rockets.md`
- `C:/Dev/DDC/PID-Calibration-Skills/Ref/arduplot-Pypi.md`
