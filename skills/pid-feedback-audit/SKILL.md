---
name: pid-feedback-audit
description: Use before tuning any PID or PD loop to verify negative feedback direction, error sign, actuator direction, output limits, derivative and integral calculation, and Arduino serial debug output.
---

# PID 负反馈逻辑检查

## When to use

当用户要求检查 PID 程序、闭环方向、误差符号、舵机/电机方向，或准备调 PID 参数时，使用本 skill。

## 硬性规则

负反馈极性未确认前，不要调 PID 参数。

正确闭环必须满足：

```text
扰动使 error 增大
→ controller output 改变
→ 执行器推动 current 靠近 target
→ error 减小
```

如果输出让误差继续变大，系统是正反馈。必须先修正符号或方向。

## 代码检查清单

检查用户代码时，重点看：

1. `error = target - current` 是否符合传感器方向。
2. 输出为正时，执行器运动方向是否让 `current` 靠近 `target`。
3. 是否存在需要反转的映射，例如 `servo.write(center + output)` 或 `servo.write(center - output)`。
4. 输出是否使用 `constrain()` 限幅，避免撞机械限位。
5. D 项是否使用实际 `dt`：`derivative = (error - lastError) / dt`。
6. I 项是否使用实际 `dt` 并有限幅：`integral = constrain(integral, min, max)`。
7. 目标值突变时是否需要重置积分或限制积分累加。
8. 串口调试输出是否适合绘图工具；若用于 arduplot，必须输出纯数值列。

## 舵机云台手动扰动测试

1. 固定目标角度，例如 `target = 90`。
2. 使用很小的 `Kp`，先设 `Ki = 0`、`Kd = 0`。
3. 手动把云台从目标位置推开，例如推到 45° 或 135°。
4. 观察 `error` 和 `output`。
5. 确认舵机输出方向会把云台推回 90°。
6. 若舵机把云台推得更远，立即断电或禁用输出，修正方向。

## 常见修复方式

只选择一种最清晰的修复方式，不要同时改多个方向：

```cpp
error = target - current;
```

可改为：

```cpp
error = current - target;
```

或者保持误差定义，反转输出：

```cpp
output = -output;
```

或者反转舵机映射：

```cpp
servo.write(centerAngle - output);
```

## 安全要求

- 初次上电使用小增益和小输出限幅。
- 舵机云台先确认机械限位，避免堵转。
- 输出方向不确定时，不要让系统高速闭环。
- 发现 error 越控越大时，立即停止调参，回到负反馈检查。

## Reference sources

- `C:/Dev/DDC/PID-Calibration-Skills/Ref/Skills-PID-Calib-Harry.md`
- `C:/Dev/DDC/PID-Calibration-Skills/Ref/Skills-PID-Calib-Rockets.md`
