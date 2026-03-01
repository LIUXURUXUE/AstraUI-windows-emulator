// 模拟器字体实现
// 提供基础的字体度量，无需完整 u8g2 字体数据

#include "u8g2.h"
#include <string.h>

// 模拟器全局 u8g2 实例
u8g2_t u8g2_simulator = {0};

// 当前字体
static const unsigned char* current_font = nullptr;

// 字体函数实现
void u8g2_SetFont(u8g2_t* u8g2, const unsigned char* font) {
    (void)u8g2;
    current_font = font;
}

uint8_t u8g2_GetFontAscent(u8g2_t* u8g2) {
    (void)u8g2;
    // 根据当前字体返回不同高度
    if (current_font == u8g2_font_Cascadia) return 14;
    return 8;  // 默认字体高度
}

uint8_t u8g2_GetFontDescent(u8g2_t* u8g2) {
    (void)u8g2;
    return 0;
}

uint8_t u8g2_GetMaxCharHeight(u8g2_t* u8g2) {
    return u8g2_GetFontAscent(u8g2) - u8g2_GetFontDescent(u8g2);
}

uint8_t u8g2_GetMaxCharWidth(u8g2_t* u8g2) {
    (void)u8g2;
    if (current_font == u8g2_font_Cascadia) return 7;
    return 6;  // 默认字符宽度
}

uint8_t u8g2_GetStrWidth(u8g2_t* u8g2, const char* str) {
    (void)u8g2;
    if (!str) return 0;
    return strlen(str) * u8g2_GetMaxCharWidth(u8g2);
}

// 字体数据占位符（可替换为真实字体）
const unsigned char u8g2_font_myfont[] = {
    0x00, 0x00, 0x00, 0x00,  // 字体头占位
};

const unsigned char u8g2_font_Cascadia[] = {
    0x00, 0x00, 0x00, 0x00,  // 字体头占位
};
