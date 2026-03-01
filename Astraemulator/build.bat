@echo off
setlocal

echo ==========================================
echo Astra UI Emulator 构建脚本
echo ==========================================

REM 创建构建目录
if not exist build mkdir build
cd build

REM 运行CMake配置
echo 正在配置项目...
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release

if errorlevel 1 (
    echo CMake配置失败！
    pause
    exit /b 1
)

REM 构建项目
echo 正在构建项目...
cmake --build . --target AstraEmulator --config Release

if errorlevel 1 (
    echo 构建失败！
    pause
    exit /b 1
)

echo.
echo ==========================================
echo 构建成功！
echo 可执行文件位置: build\bin\AstraEmulator.exe
echo ==========================================
echo.

REM 询问是否运行
set /p run="是否立即运行? (y/n): "
if /i "%run%"=="y" (
    echo 启动 AstraEmulator...
    start bin\AstraEmulator.exe
)

endlocal
