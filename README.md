# Arduino PID Calibration Skills

[简体中文](README.zh-CN.md)

A Claude Code skill collection for Arduino and ESP32 PID/PD tuning. It helps users choose the right control loop, verify negative feedback logic, compile and upload firmware, install and run `arduplot`, and tune PID parameters from plotted serial data.

The default example is servo gimbal PD tuning, but the workflow also applies to position loops, speed loops, current loops, temperature control, and cascaded control systems.

## Features

- Select the right control strategy: position loop, speed loop, current loop, cascaded loop, PI, PD, or PID.
- Audit PID negative feedback direction before tuning.
- Guide Arduino Uno, Nano, Mega, ESP32, and ESP32-S3 firmware upload workflows.
- Install and configure `arduplot` from PyPI.
- Standardize Arduino serial output for `arduplot`.
- Diagnose `Kp`, `Kd`, and `Ki` from plotted curves.
- Provide servo gimbal PD examples, tuning logs, and upload checklists.

## Core Workflow

```text
Understand the control target
→ Choose the control loop and control law
→ Verify negative feedback direction
→ Compile and upload Arduino firmware
→ Install and run arduplot
→ Tune P, D, and I from plotted curves
```

Key tuning rule:

```text
Check direction first, then tune P;
P gives force, D provides braking;
PD is often enough, I removes steady-state error;
Large P causes low-frequency swing,
large D causes high-frequency jitter,
large I causes slow overshoot and windup.
```

## Skills

| Skill | Purpose |
|---|---|
| `pid-control-intake` | Understand the control target and select position, speed, current, cascaded, or other control strategies. |
| `pid-feedback-audit` | Check PID/PD negative feedback direction, error sign, actuator direction, and output limits. |
| `arduino-firmware-workflow` | Guide firmware compilation, upload, board selection, serial port setup, and servo library choices. |
| `arduplot-setup` | Install `arduplot`, configure labels, `plotcfg.json`, COM ports, and serial data format. |
| `pid-plot-tuning` | Interpret `arduplot` curves and decide whether to increase, reduce, or keep `Kp`, `Kd`, or `Ki`. |

## Repository Layout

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

## Quick Start

### 1. Choose the control loop

Start with `pid-control-intake` when the control target is unclear.

Typical outcomes:

- Servo gimbal angle tracking: position loop, start with PD.
- DC motor speed control: speed loop, usually PI or PID.
- Motor current or torque control: current loop, usually PI.
- High-inertia position control: position outer loop plus speed inner loop.
- Temperature control: PI or PID, use D carefully.

### 2. Verify negative feedback

Before tuning any parameter, use `pid-feedback-audit`.

The loop must satisfy:

```text
A disturbance increases error
→ controller output changes
→ actuator moves current toward target
→ error decreases
```

If the actuator pushes the system farther away from the target, stop tuning and fix the sign or actuator direction first.

### 3. Upload firmware

Use `arduino-firmware-workflow` to confirm:

- Board: Uno, Nano, Mega, ESP32, ESP32-S3, or another board.
- Toolchain: Arduino IDE, `arduino-cli`, PlatformIO, or a VSCode extension.
- Serial port and baud rate.
- Servo library: `Servo.h` for AVR boards, `ESP32Servo` for ESP32 boards.

Example `arduino-cli` commands:

```bash
arduino-cli compile --fqbn <FQBN> <SKETCH_DIR>
arduino-cli upload -p <PORT> --fqbn <FQBN> <SKETCH_DIR>
```

### 4. Install and run arduplot

Check installation:

```bash
python -m pip show arduplot
arduplot --help
```

Install if needed:

```bash
python -m pip install --user arduplot
```

Run a serial plot:

```powershell
arduplot -p COM36 -b 115200 target current error output
```

### 5. Tune from curves

Use `pid-plot-tuning` and follow this order:

1. Verify negative feedback.
2. Set `Ki = 0` and `Kd = 0`.
3. Increase `Kp` from a small value.
4. Back off `Kp` after slight low-frequency oscillation appears.
5. Add a small `Kd` to reduce overshoot.
6. Add a small `Ki` only if steady-state error remains after PD is stable.

## arduplot Serial Format

`arduplot` expects whitespace-separated numeric columns. Labels are passed through command-line arguments or `plotcfg.json`; do not print labels in the Arduino serial stream.

Correct:

```text
90.000 87.500 2.500 1.250
90.000 88.100 1.900 0.900
```

Incorrect:

```text
Target:90 Current:87.5 Error:2.5 Output:1.25
sin:-0.413,cos:-0.911
```

Arduino output example:

```cpp
Serial.print(target, 3);
Serial.print(' ');
Serial.print(current, 3);
Serial.print(' ');
Serial.print(error, 3);
Serial.print(' ');
Serial.println(output, 3);
```

## Servo Gimbal PD Tuning

For servo gimbals, start with PD rather than full PID:

- `P` pulls the gimbal toward the target.
- `D` brakes motion and reduces overshoot.
- `I` should only be added for persistent steady-state error, and it must be clamped.

Recommended plot columns:

```text
target current error output
```

Recommended command:

```powershell
arduplot -p COM36 -b 115200 target current error output
```

## Safety Notes

- Always verify negative feedback before tuning.
- Start with small gains and conservative output limits.
- Keep servo and motor mechanisms away from hard stops.
- Stop immediately if the error grows after control starts.
- Do not use the Arduino Serial Monitor and `arduplot` on the same port at the same time.

## Contributing

Contributions are welcome. Please keep each skill focused on one responsibility, keep Arduino examples minimal, and preserve the `arduplot` numeric-only serial format.

## License

No license has been specified yet. Add a license file before distributing or reusing this project publicly.
