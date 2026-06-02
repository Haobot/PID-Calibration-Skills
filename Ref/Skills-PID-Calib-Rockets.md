# pid-tuning/SKILL.md

markdown --- name: pid-tuning description: Use when tuning PID/PD control loops for Arduino, ESP32, Unihiker K10, motors, balancing robots, servos, temperature control, line following, or any closed-loop control system using serial plotter data. ---  # PID Tuning Skill  ## Overview  Practical PID/PD tuning workflow for embedded control systems.  **Core principle:** first confirm negative feedback, then tune P, then D, and only use I when steady-state error must be removed.  ## When to Use  - Tuning PID or PD parameters - Debugging unstable closed-loop control - Motor speed or position control - Self-balancing robot - Servo control - Temperature control - Line-following robot - Arduino Serial Plotter based tuning - ESP32 / Arduino / Unihiker K10 control loop projects  ## PID Terms  cpp
error = target - current;
output = Kp * error + Ki * integral + Kd * derivative;
 - `Kp`: proportional term, controls response strength - `Ki`: integral term, removes steady-state error - `Kd`: derivative term, damps motion and reduces overshoot  ## Mandatory First Check: Feedback Direction  Before tuning any parameter, verify the signs.  The system must form negative feedback: text
error increases
→ controller output changes
→ actuator moves system toward target
→ error decreases
 If increasing output makes the error larger, the feedback direction is wrong.  Fix one of these: cpp
error = target - current;
// or
error = current - target;

// or reverse motor/output direction
output = -output;
 Do not tune PID before this is correct.  ## Recommended Tuning Order text
1. Check feedback sign
2. Set Ki = 0
3. Set Kd = 0
4. Tune Kp first
5. Add Kd from small value
6. Add Ki only if steady-state error remains
 ## Step 1: Tune P  Start with: cpp
Ki = 0;
Kd = 0;
 Increase `Kp` gradually.  ### Kp too small  Symptoms:  - slow response - weak correction - cannot reach target quickly - may have obvious steady-state error  ### Kp too large  Symptoms:  - low-frequency oscillation - system swings around the target - slow left-right or up-down wobble  Fix: text
Reduce Kp.
 ## Step 2: Tune D  After P is roughly usable, increase `Kd` from a very small value.  D acts like braking. It reacts to the speed of error change.  Good D behavior:  - less overshoot - faster settling - smoother response  ### Kd too large  Symptoms:  - high-frequency vibration - output jumps rapidly - motor buzzes - curve becomes noisy  Fix: text
Reduce Kd.
Add filtering if sensor noise is large.
 ## Step 3: Tune I  For many robots and motion systems, PD is enough.  Use I only when the system has steady-state error.  Example: text
target = 100
current stabilizes at 96
error remains 4
 Then add a small `Ki`.  ### Ki too large  Symptoms:  - overshoot becomes large - recovery becomes slow - long-period oscillation - integral windup  Fix: text
Reduce Ki.
Limit integral accumulation.
Reset integral when target changes.
 ## Arduino Serial Plotter Output  Always output target, current, error, and output. cpp
Serial.print(target);
Serial.print(",");

Serial.print(current);
Serial.print(",");

Serial.print(error);
Serial.print(",");

Serial.println(output);
 Use Arduino Serial Plotter, Serial Studio, VOFA+, or Python to watch the curves.  ## Minimal PID Code Pattern cpp
float target = 0;
float current = 0;

float Kp = 1.0;
float Ki = 0.0;
float Kd = 0.0;

float error = 0;
float lastError = 0;
float integral = 0;
float derivative = 0;
float output = 0;

unsigned long lastTime = 0;

void updatePID() {
  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0;

  if (dt <= 0) return;

  error = target - current;

  integral += error * dt;
  integral = constrain(integral, -1000, 1000);

  derivative = (error - lastError) / dt;

  output = Kp * error + Ki * integral + Kd * derivative;

  lastError = error;
  lastTime = now;
}
 ## Debug Checklist  | Symptom | Likely Cause | Fix | |---|---|---| | Error gets larger after control starts | Feedback direction is wrong | Reverse error sign or output direction | | Response is too slow | Kp too small | Increase Kp | | Low-frequency oscillation | Kp too large | Reduce Kp | | High-frequency vibration | Kd too large or sensor noise | Reduce Kd or filter input | | Always below or above target | Ki too small or missing | Add small Ki | | Overshoot and slow recovery | Ki too large / windup | Reduce Ki and clamp integral | | Output saturates | Control range too small or gain too high | Limit output and retune |  ## Practical Rules  - PD is often enough for robots and motion control. - I is mainly for steady-state error. - Tune from small values. - Watch curves, not only physical motion. - Never tune before confirming negative feedback. - Large P usually causes low-frequency oscillation. - Large D usually causes high-frequency vibration. - Large I usually causes overshoot and slow recovery.  ## Quick Memory text
先看方向，再调 P；
P 定力度，D 管刹车；
PD 足够，I 消静差；
P 大低频晃，D 大高频抖，I 大慢慢飘。
 ## Files text
pid-tuning/
├── SKILL.md
└── references/
    └── pid-tuning-guide.md
 
:::

建议目录名用：

bash pid-tuning 

然后放到：

bash ~/.agents/skills/pid-tuning/SKILL.md