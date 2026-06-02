# arduplot 数据格式与使用参考

## 版本

当前项目以 arduplot 0.2.9 实测行为为准。

## 安装

```bash
python -m pip install --user arduplot
```

依赖：matplotlib、click、pyserial。

## 命令行参数

| 参数 | 含义 |
|---|---|
| `-p <PORT>` | 串口端口 |
| `-b <BAUD>` | 波特率，默认 115200 |
| `-t <TITLE>` | 图标题 |
| `-w <WIDTH>` | 显示宽度 |
| `-e <PERIOD>` | 刷新周期，单位 ms，默认 1000 |
| `-n` | 从标准输入读取 |
| `-s <PORT>` | TCP socket 端口 |
| 末尾单词 | 曲线标签 |

## 数据格式

arduplot 按空白字符拆分每行，对每个字段执行 `float()`。

正确：每行空白分隔纯数值。

```text
90.000 87.500 2.500 1.250
```

错误：带标签或逗号分隔。

```text
Target:90 Current:87.5 Error:2.5 Output:1.25
sin:-0.413,cos:-0.911
```

## plotcfg.json

在项目目录放置此文件后，arduplot 会自动读取配置，无需每次传参。

```json
{
  "label": ["target", "current", "error", "output"],
  "title": "Servo Gimbal PD Tuning",
  "width": 500
}
```

## 常见命令示例

Windows 串口：

```powershell
arduplot -p COM36 -b 115200 target current error output
```

带标题和宽度：

```powershell
arduplot -p COM36 -b 115200 -t "Gimbal PD" -w 200 target current error output
```

快速刷新：

```powershell
arduplot -p COM36 -b 115200 -e 50 target current error output
```

标准输入测试：

```powershell
python waves.py | arduplot -n -w 500 -e 10 sin cos
```

## 串口占用注意

Arduino IDE Serial Monitor 和 arduplot 不能同时使用同一串口。

1. 先关闭 Serial Monitor。
2. 再启动 arduplot。

## 本项目参考

`Src/TestMath/TestMath.ino` 演示了 arduplot 兼容的最小输出格式。
