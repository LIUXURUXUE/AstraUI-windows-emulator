#pragma once

#include "../../hal/hal.h"
#include <windows.h>

class WindowsGDI_HAL : public HAL {
private:
    // 窗口相关
    HWND hwnd;
    HDC hdc;
    HDC memDC;
    HBITMAP memBitmap;
    HBITMAP oldBitmap;
    
    // 画布缓冲区（128x64，单色）
    static const int WIDTH = 128;
    static const int HEIGHT = 64;
    static const int SCALE = 4;  // 放大倍数
    uint8_t canvasBuffer[WIDTH * HEIGHT / 8];  // 每个像素1位
    
    // 字体（简化实现）
    const uint8_t* currentFont;
    
    // 绘图类型
    uint8_t drawType;  // 1=实色，2=反色
    
    // 按键状态
    bool keyState[key::KEY_NUM];
    
    // 窗口过程函数
    static LRESULT CALLBACK wndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    static WindowsGDI_HAL* instance;
    
public:
    WindowsGDI_HAL();
    ~WindowsGDI_HAL();
    
    std::string type() override { return "Windows_GDI"; }
    
    void init() override;
    
    // Canvas
    void* _getCanvasBuffer() override { return canvasBuffer; }
    uint8_t _getBufferTileHeight() override { return HEIGHT; }
    uint8_t _getBufferTileWidth() override { return WIDTH; }
    void _canvasUpdate() override;
    void _canvasClear() override;
    
    // Font
    void _setFont(const uint8_t* _font) override;
    uint8_t _getFontWidth(std::string& _text) override;
    uint8_t _getFontHeight() override;
    
    // Draw type
    void _setDrawType(uint8_t _type) override;
    
    // Graphics
    void _drawPixel(float _x, float _y) override;
    void _drawEnglish(float _x, float _y, const std::string& _text) override;
    void _drawChinese(float _x, float _y, const std::string& _text) override;
    void _drawVDottedLine(float _x, float _y, float _h) override;
    void _drawHDottedLine(float _x, float _y, float _l) override;
    void _drawVLine(float _x, float _y, float _h) override;
    void _drawHLine(float _x, float _y, float _l) override;
    void _drawBMP(float _x, float _y, float _w, float _h, const uint8_t* _bitMap) override;
    void _drawBox(float _x, float _y, float _w, float _h) override;
    void _drawRBox(float _x, float _y, float _w, float _h, float _r) override;
    void _drawFrame(float _x, float _y, float _w, float _h) override;
    void _drawRFrame(float _x, float _y, float _w, float _h, float _r) override;
    
    // System
    void _delay(unsigned long _mill) override;
    unsigned long _millis() override;
    unsigned long _getTick() override;
    unsigned long _getRandomSeed() override;
    
    // Beep（简单实现）
    void _beep(float _freq) override;
    void _beepStop() override;
    void _setBeepVol(uint8_t _vol) override;
    
    // Screen
    void _screenOn() override {}
    void _screenOff() override {}
    
    // Key
    bool _getKey(key::KEY_INDEX _keyIndex) override;
    bool _getAnyKey() override;
    void _keyScan() override;
    void _keyTest() override;
    
    // 消息处理
    void processMessages();
};
