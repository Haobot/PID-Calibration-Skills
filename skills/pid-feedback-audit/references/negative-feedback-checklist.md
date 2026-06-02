# 负反馈极性检查清单

## 判据

闭环系统必须满足：

```text
error 增大 → controller output 改变 → 执行器推动 current 靠近 target → error 减小
```

如果 output 让 error 继续增大，系统处于正反馈，必须立即修正。

## 代码审查要点

1. 误差定义是否与传感器方向一致：
   - `error = target - current` 通常正确，但取决于传感器安装方向。
2. 输出方向是否与执行器运动方向一致：
   - 输出为正时，执行器是否让 current 靠近 target。
3. 舵机映射是否包含反转：
   - `servo.write(center + output)` 或 `servo.write(center - output)`。
4. 输出是否限幅：
   - `constrain(output, min, max)` 防止撞机械限位。
5. D 项是否使用实际 dt：
   - `derivative = (error - lastError) / dt`。
6. I 项是否使用实际 dt 并有限幅：
   - `integral += error * dt`。
   - `integral = constrain(integral, -limit, limit)`。
7. 目标值突变时是否需要重置积分。

## 舵机云台手动扰动测试

1. 设定固定目标角度，例如 `target = 90`。
2. 使用很小的 Kp，先设 Ki = 0、Kd = 0。
3. 手动把云台推离目标位置。
4. 观察误差符号和控制输出方向。
5. 确认舵机输出会把云台推回目标位置。
6. 若舵机把云台推得更远，修正方向后再继续。

## 修复方式选择

只选一种最清晰的方式：

1. 反转误差符号：`error = current - target`。
2. 反转输出：`output = -output`。
3. 反转舵机映射：`servo.write(centerAngle - output)`。
4. 修正传感器安装方向。

## 安全提示

- 初次上电使用小增益。
- 输出限幅从小范围开始。
- 发现 error 越控越大时，立即断电。
- 确认舵机不会撞到机械限位。
