---
name: pid-control-intake
description: Use when selecting a PID, PI, or PD control strategy for Arduino or ESP32 closed-loop projects, including servo gimbals, motor position loops, speed loops, current loops, temperature control, or cascaded control.
---

# PID 控制目标访谈与方案匹配

## When to use

当用户准备做 Arduino/ESP32 闭环控制，但还不确定该用位置环、速度环、电流环、PD、PI、PID 或串级控制时，使用本 skill。

典型触发问题：

- “我这个项目该用位置环还是速度环？”
- “舵机云台应该用 PID 还是 PD？”
- “电机转速、电流、位置分别怎么选控制环？”
- “帮我设计 PID 控制方案。”

## 核心原则

先明确控制目标，再写 PID。不要在没有确认目标量、反馈量、执行器和输出限制前直接给参数。

## 必问问题

一次只问必要问题。若用户已给出信息，不要重复询问。

1. 控制对象是什么？例如舵机云台、直流电机、无刷电机、加热器、循迹车。
2. 目标量是什么？例如角度、位置、速度、电流、温度、压力。
3. 反馈传感器是什么？例如编码器、IMU、电位器、电流采样、电压采样、温度传感器。
4. 执行器输入是什么？例如舵机角度、PWM、方向引脚、电流给定。
5. 控制周期或采样周期是多少？若未知，先要求估计或测量。
6. 输出范围和机械限位是什么？例如舵机 0°~180°，PWM -255~255。
7. 是否必须消除静差？若不是，优先避免 I 项。

## 控制方案匹配表

| 场景 | 推荐控制环 | 推荐控制律 | 说明 |
|---|---|---|---|
| 舵机云台角度跟踪 | 位置环 | PD 起步 | 舵机内部通常已有位置闭环，外层 I 要谨慎 |
| 普通舵机指向目标 | 位置环 | P/PD | 先保证方向和限幅，必要时加 D 抑制过冲 |
| 直流电机转速 | 速度环 | PI 或 PID | 速度稳态误差通常需要 I |
| 直流电机位置 | 位置环，必要时串级速度环 | PD 或 位置 P + 速度 PI | 惯量大时优先考虑串级 |
| 电机电流或力矩 | 电流环 | PI | 电流环通常是内环，频率较高 |
| 温度控制 | 慢过程控制 | PI/PID | D 项容易放大噪声，谨慎使用 |
| 循迹或平衡小车 | 角度/偏差环 | PD/PID | 先确认传感器方向和执行器方向 |

## 输出模板

完成访谈后，按以下格式给出建议：

```text
推荐控制目标：<位置环/速度环/电流环/串级控制/其他>
推荐控制律：<P/PI/PD/PID>
原因：<结合对象、传感器、执行器说明>
初始调参顺序：先验证负反馈 → 调 P → 加 D → 必要时加 I
建议串口数据列：target current error output
下一步：进入负反馈极性检查
风险：<机械限位、堵转、传感器噪声、积分饱和等>
```

## 舵机云台默认建议

舵机云台的默认建议是位置环 PD：

- `P` 负责把云台拉向目标角度。
- `D` 负责刹车，抑制过冲和振荡。
- `I` 只在 PD 已稳定但仍有明显静差时加入，并且必须积分限幅。

## Reference sources

- `C:/Dev/DDC/PID-Calibration-Skills/Ref/Skills-PID-Calib-Harry.md`
- `C:/Dev/DDC/PID-Calibration-Skills/Ref/Skills-PID-Calib-Rockets.md`
