#include "win_hal.h"
#include <cstring>
#include <thread>
#include <chrono>
#include <windows.h>
#include "../../hal/hal_dreamCore/components/oled/graph_lib/u8g2/u8g2.h"

WindowsGDI_HAL* WindowsGDI_HAL::instance = nullptr;

WindowsGDI_HAL::WindowsGDI_HAL() {
    instance = this;
    memset(canvasBuffer, 0, sizeof(canvasBuffer));
    memset(keyState, 0, sizeof(keyState));
    currentFont = nullptr;
    drawType = 1;
    hwnd = nullptr;
    hdc = nullptr;
    memDC = nullptr;
    memBitmap = nullptr;
    oldBitmap = nullptr;
}

WindowsGDI_HAL::~WindowsGDI_HAL() {
    if (memDC) {
        if (oldBitmap) SelectObject(memDC, oldBitmap);
        if (memBitmap) DeleteObject(memBitmap);
        DeleteDC(memDC);
    }
    if (hwnd) {
        DestroyWindow(hwnd);
    }
}

void WindowsGDI_HAL::init() {
    // 注册窗口类
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = wndProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "AstraEmulator";
    
    if (!RegisterClassEx(&wc)) {
        MessageBox(nullptr, "窗口注册失败", "错误", MB_OK);
        return;
    }
    
    // 创建窗口
    int windowWidth = WIDTH * SCALE;
    int windowHeight = HEIGHT * SCALE;
    
    hwnd = CreateWindowEx(
        0,
        "AstraEmulator",
        "Astra UI Emulator",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        windowWidth + 16,  // 加上边框
        windowHeight + 39, // 加上标题栏
        nullptr,
        nullptr,
        GetModuleHandle(nullptr),
        nullptr
    );
    
    if (!hwnd) {
        MessageBox(nullptr, "窗口创建失败", "错误", MB_OK);
        return;
    }
    
    // 获取DC
    hdc = GetDC(hwnd);
    
    // 创建内存DC和位图
    memDC = CreateCompatibleDC(hdc);
    memBitmap = CreateCompatibleBitmap(hdc, WIDTH, HEIGHT);
    oldBitmap = (HBITMAP)SelectObject(memDC, memBitmap);
    
    // 显示窗口
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    
    // 设置黑色背景
    PatBlt(memDC, 0, 0, WIDTH, HEIGHT, BLACKNESS);
}

LRESULT CALLBACK WindowsGDI_HAL::wndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (!instance) return DefWindowProc(hwnd, msg, wParam, lParam);
    
    switch (msg) {
        case WM_KEYDOWN:
            switch (wParam) {
                case VK_LEFT:
                case 'A':
                    instance->keyState[key::KEY_0] = true;
                    break;
                case VK_RIGHT:
                case 'D':
                    instance->keyState[key::KEY_1] = true;
                    break;
            }
            break;
            
        case WM_KEYUP:
            switch (wParam) {
                case VK_LEFT:
                case 'A':
                    instance->keyState[key::KEY_0] = false;
                    break;
                case VK_RIGHT:
                case 'D':
                    instance->keyState[key::KEY_1] = false;
                    break;
            }
            break;
            
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

void WindowsGDI_HAL::processMessages() {
    MSG msg;
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void WindowsGDI_HAL::_canvasUpdate() {
    // 将缓冲区绘制到内存DC
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int byteIndex = (y * WIDTH + x) / 8;
            int bitIndex = x % 8;
            bool pixel = (canvasBuffer[byteIndex] >> (7 - bitIndex)) & 0x01;
            
            COLORREF color = pixel ? RGB(255, 255, 255) : RGB(0, 0, 0);
            SetPixel(memDC, x, y, color);
        }
    }
    
    // 将内存DC绘制到窗口（放大）
    StretchBlt(hdc, 8, 8, WIDTH * SCALE, HEIGHT * SCALE,
               memDC, 0, 0, WIDTH, HEIGHT, SRCCOPY);
}

void WindowsGDI_HAL::_canvasClear() {
    memset(canvasBuffer, 0, sizeof(canvasBuffer));
}

void WindowsGDI_HAL::_setFont(const uint8_t* _font) {
    currentFont = _font;
    u8g2_SetFont(&u8g2_simulator, _font);
}

uint8_t WindowsGDI_HAL::_getFontWidth(std::string& _text) {
    // 使用 u8g2 计算字符串宽度
    return u8g2_GetStrWidth(&u8g2_simulator, _text.c_str());
}

uint8_t WindowsGDI_HAL::_getFontHeight() {
    // 使用 u8g2 获取字体高度
    return u8g2_GetMaxCharHeight(&u8g2_simulator);
}

void WindowsGDI_HAL::_setDrawType(uint8_t _type) {
    drawType = _type;
}

void WindowsGDI_HAL::_drawPixel(float _x, float _y) {
    if (_x < 0 || _x >= WIDTH || _y < 0 || _y >= HEIGHT) return;
    
    int x = static_cast<int>(_x);
    int y = static_cast<int>(_y);
    int byteIndex = (y * WIDTH + x) / 8;
    int bitIndex = x % 8;
    
    if (drawType == 1) {
        // 实色：设置像素
        canvasBuffer[byteIndex] |= (1 << (7 - bitIndex));
    } else if (drawType == 2) {
        // 反色：翻转像素
        canvasBuffer[byteIndex] ^= (1 << (7 - bitIndex));
    }
}

void WindowsGDI_HAL::_drawEnglish(float _x, float _y, const std::string& _text) {
    // 简化实现：使用GDI文本绘制（仅为演示）
    SetBkMode(memDC, TRANSPARENT);
    SetTextColor(memDC, RGB(255, 255, 255));
    
    // 在实际OLED缓冲区中绘制简单方块代替文字
    for (size_t i = 0; i < _text.length(); i++) {
        for (int dy = 0; dy < 8; dy++) {
            for (int dx = 0; dx < 6; dx++) {
                _drawPixel(_x + i * 6 + dx, _y - 8 + dy);
            }
        }
    }
}

void WindowsGDI_HAL::_drawChinese(float _x, float _y, const std::string& _text) {
    // 简化实现：中文显示为方块
    for (size_t i = 0; i < _text.length(); i += 3) {  // 假设UTF-8，3字节一个汉字
        for (int dy = 0; dy < 12; dy++) {
            for (int dx = 0; dx < 12; dx++) {
                _drawPixel(_x + (i / 3) * 13 + dx, _y - 12 + dy);
            }
        }
    }
}

void WindowsGDI_HAL::_drawVDottedLine(float _x, float _y, float _h) {
    for (int i = 0; i < static_cast<int>(_h); i += 2) {
        _drawPixel(_x, _y + i);
    }
}

void WindowsGDI_HAL::_drawHDottedLine(float _x, float _y, float _l) {
    for (int i = 0; i < static_cast<int>(_l); i += 2) {
        _drawPixel(_x + i, _y);
    }
}

void WindowsGDI_HAL::_drawVLine(float _x, float _y, float _h) {
    for (int i = 0; i < static_cast<int>(_h); i++) {
        _drawPixel(_x, _y + i);
    }
}

void WindowsGDI_HAL::_drawHLine(float _x, float _y, float _l) {
    for (int i = 0; i < static_cast<int>(_l); i++) {
        _drawPixel(_x + i, _y);
    }
}

void WindowsGDI_HAL::_drawBMP(float _x, float _y, float _w, float _h, const uint8_t* _bitMap) {
    // 简化实现：绘制方块代替位图
    for (int y = 0; y < static_cast<int>(_h); y++) {
        for (int x = 0; x < static_cast<int>(_w); x++) {
            _drawPixel(_x + x, _y + y);
        }
    }
}

void WindowsGDI_HAL::_drawBox(float _x, float _y, float _w, float _h) {
    for (int y = 0; y < static_cast<int>(_h); y++) {
        for (int x = 0; x < static_cast<int>(_w); x++) {
            _drawPixel(_x + x, _y + y);
        }
    }
}

void WindowsGDI_HAL::_drawRBox(float _x, float _y, float _w, float _h, float _r) {
    // 简化：忽略圆角，绘制普通方块
    _drawBox(_x, _y, _w, _h);
}

void WindowsGDI_HAL::_drawFrame(float _x, float _y, float _w, float _h) {
    // 上横线
    _drawHLine(_x, _y, _w);
    // 下横线
    _drawHLine(_x, _y + _h - 1, _w);
    // 左竖线
    _drawVLine(_x, _y, _h);
    // 右竖线
    _drawVLine(_x + _w - 1, _y, _h);
}

void WindowsGDI_HAL::_drawRFrame(float _x, float _y, float _w, float _h, float _r) {
    // 简化：忽略圆角，绘制普通框
    _drawFrame(_x, _y, _w, _h);
}

void WindowsGDI_HAL::_delay(unsigned long _mill) {
    std::this_thread::sleep_for(std::chrono::milliseconds(_mill));
}

unsigned long WindowsGDI_HAL::_millis() {
    return static_cast<unsigned long>(GetTickCount64());
}

unsigned long WindowsGDI_HAL::_getTick() {
    return static_cast<unsigned long>(GetTickCount64());
}

unsigned long WindowsGDI_HAL::_getRandomSeed() {
    return static_cast<unsigned long>(GetTickCount64());
}

void WindowsGDI_HAL::_beep(float _freq) {
    // 使用Windows Beep函数
    Beep(static_cast<DWORD>(_freq), 100);
}

void WindowsGDI_HAL::_beepStop() {
    // Windows Beep不支持停止，简化处理
}

void WindowsGDI_HAL::_setBeepVol(uint8_t _vol) {
    // Windows Beep不支持音量控制，简化处理
}

bool WindowsGDI_HAL::_getKey(key::KEY_INDEX _keyIndex) {
    return keyState[_keyIndex];
}

bool WindowsGDI_HAL::_getAnyKey() {
    for (int i = 0; i < key::KEY_NUM; i++) {
        if (keyState[i]) return true;
    }
    return false;
}

void WindowsGDI_HAL::_keyScan() {
    // 调用基类实现
    HAL::_keyScan();
}

void WindowsGDI_HAL::_keyTest() {
    HAL::_keyTest();
}
