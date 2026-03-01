# Astra UI Emulator v1.0 (Windows GDI)

## 功能简介

这是一个基于 **Windows GDI** 的 Astra UI 模拟器，可以在 Windows 64位平台上运行和测试 Astra UI 框架，无需实际硬件。

## 按键映射

| 键盘按键 | Astra UI 按键 | 功能 |
|---------|--------------|------|
| `A` 或 `←` | KEY_0 | 左键/上一项 |
| `D` 或 `→` | KEY_1 | 右键/下一项 |

## 构建说明

### 前置要求

1. **CMake** (3.10 或更高版本)
2. **MinGW-w64** 或 **Visual Studio** 编译器

### 构建步骤

#### 方法一：使用构建脚本（推荐）

双击运行 `build.bat`：
```bash
build.bat
```

脚本会自动：
1. 创建构建目录
2. 配置 CMake 项目
3. 编译可执行文件
4. 询问是否立即运行

#### 方法二：手动构建

```bash
# 创建构建目录
mkdir build
cd build

# 配置项目（MinGW）
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release

# 或 Visual Studio
cmake .. -G "Visual Studio 16 2019" -A x64

# 构建
cmake --build . --config Release
```

## 项目结构

```
Astraemulator/
├── CMakeLists.txt          # CMake 构建配置
├── build.bat               # Windows 构建脚本
├── src/
│   ├── main.cpp           # 主程序入口
│   └── win_hal.h/cpp      # Windows GDI HAL 实现
└── README.md              # 本文件
```

## 技术特点

### 1. 纯 Windows GDI 实现
- 不依赖第三方库（如 SDL2）
- 使用原生 Windows API
- 轻量级，启动快速

### 2. 显示系统
- 原始分辨率：128x64（单色）
- 显示放大：4倍（512x256）
- 使用内存 DC 双缓冲，避免闪烁

### 3. 按键系统
- 支持单击、长按检测
- 内置消抖和状态机
- 每 5ms 扫描一次

### 4. 绘图功能
- 完整实现 HAL 接口
- 支持像素、线条、矩形、文字等
- 实色/反色两种绘制模式

## 已实现功能

- ✅ 窗口创建和管理
- ✅ 画布缓冲区（128x64 单色）
- ✅ 图形绘制（像素、线条、矩形等）
- ✅ 文字渲染（英文/中文简化）
- ✅ 按键输入处理
- ✅ 定时器/延时
- ✅ 蜂鸣器模拟（Windows Beep）
- ✅ 消息循环

## 待优化功能

- ⏳ 完善字体渲染（集成 u8g2 字体）
- ⏳ 位图显示优化
- ⏳ 性能优化
- ⏳ 更多按键支持
- ⏳ 截图功能
- ⏳ 帧率显示

## 许可证

本项目基于 GPL-3.0 协议开源，详见项目根目录的 LICENSE.txt

## 更新日志

### v1.0 (2024-02-18)
- 初始版本
- 基于 Windows GDI 实现
- 支持基本绘图和按键
- 模拟 128x64 OLED 显示
