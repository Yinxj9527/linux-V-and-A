# h264lab

一个 C/C++ + FFmpeg 库 + libx264 的媒体分析与转码命令行工具。

## 环境

| 项 | 值 |
|---|---|
| 操作系统 | WSL2 + Ubuntu 22.04 |
| 编译器 | 自选 |
| FFmpeg | 自选 |
| CMake | 自选 |

## 构建

## 运行

## 目录结构

```
.
├── CMakeLists.txt          # 由你创建
├── README.md
├── docs/
│   ├── BRIEF.md            # 项目说明
│   └── NOTES.md            # 概念笔记与阶段笔记
├── scripts/
│   └── run_checks.sh       # 自测脚本，每个阶段往里加命令
└── src/                    # 由你创建
```

## 工作方式

- 任务和每阶段要交付的东西见仓库里的 issue。
- 改动通过 PR 提交，从分支合到 `main`。
