---
name: arduplot-setup
description: Use when installing arduplot from PyPI, verifying the arduplot command, configuring serial plotting labels, plotcfg.json, COM ports, baud rate, or Arduino serial output for arduplot-compatible numeric plotting.
---

# arduplot 安装与串口绘图配置

## When to use

当用户需要安装、运行、排查 arduplot，或需要把 Arduino 串口输出改成 arduplot 可解析格式时，使用本 skill。

## 安装流程

先检查是否已安装：

```bash
python -m pip show arduplot
arduplot --help
```

如果未安装，再通过 PyPI 安装：

```bash
python -m pip install --user arduplot
```

安装后验证：

```bash
arduplot --help
```

注意：安装 Python 包会修改用户环境，执行前应遵守 Claude Code 权限确认。

## 串口绘图命令

Windows 示例：

```powershell
arduplot -p COM36 -b 115200 target current error output
```

常用参数：

- `-p`：串口端口。
- `-b`：波特率，默认 `115200`。
- `-t`：窗口标题。
- `-w`：显示宽度。
- `-e`：绘图刷新周期，单位 ms。
- `-n`：从标准输入读取。
- 命令末尾的单词是曲线标签。

## 数据格式硬性要求

arduplot 会按空白字符拆分每行数据，并把每个字段直接转换为浮点数。

正确格式：

```text
90.000 87.500 2.500 1.250
90.000 88.100 1.900 0.900
```

错误格式：

```text
Target:90 Current:87.5 Error:2.5 Output:1.25
sin:-0.413,cos:-0.911
```

标签不要写入串口数据。标签应通过命令行参数或 `plotcfg.json` 提供。

## 标准输入测试

可用纯数值生成器测试 arduplot：

```powershell
python waves.py | arduplot -n -w 500 -e 10 sin cos
```

## plotcfg.json

在项目目录放置 `plotcfg.json` 后，可避免每次输入标题、宽度和标签。

示例见 `templates/plotcfg.json`。

## 本项目参考示例

`Src/TestMath/TestMath.ino` 已演示最小正确格式：每行输出空白分隔的 `sin cos` 两列浮点数。

## Reference sources

- `C:/Dev/DDC/PID-Calibration-Skills/Ref/arduplot-Pypi.md`
- `C:/Dev/DDC/PID-Calibration-Skills/Src/TestMath/TestMath.ino`
- `C:/Dev/DDC/PID-Calibration-Skills/docs/superpowers/specs/2026-06-02-testmath-arduplot-design.md`
