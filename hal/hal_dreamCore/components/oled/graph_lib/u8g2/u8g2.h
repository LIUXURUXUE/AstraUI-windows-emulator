/* u8g2.h Universal 8bit Graphics Library (https://github.com/olikraus/u8g2/) Copyright (c) 2016, olikraus@gmail.com All rights reserved. Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met: * Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer. * Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution. THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. call sequence u8g2_SetupBuffer_XYZ u8x8_Setup_XYZ u8x8_SetupDefaults(u8g2); assign u8x8 callbacks u8x8->display_cb(u8x8, U8X8_MSG_DISPLAY_SETUP_MEMORY, 0, NULL); setup tile buffer Arduino Uno Text Example > FONT_ROTATION INTERSECTION CLIPPING text data bss dec hex > 8700 > x x x 7450 104 1116 8670 21de > - x x 7132 104 1115 8351 209f > x - x 7230 104 1116 8450 2102 > - - x 7010 104 1115 8229 2025 > - - - 6880 104 1115 8099 1fa3 */ 
#ifndef U8G2_H
#define U8G2_H

#include "u8x8.h"

#define U8G2_16BIT
typedef uint16_t u8g2_uint_t;
typedef int16_t u8g2_int_t;
typedef int32_t u8g2_long_t;

typedef struct u8g2_struct u8g2_t;
typedef struct u8g2_cb_struct u8g2_cb_t;

typedef void (*u8g2_update_dimension_cb)(u8g2_t *u8g2);
typedef void (*u8g2_update_page_win_cb)(u8g2_t *u8g2);
typedef void (*u8g2_draw_l90_cb)(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, u8g2_uint_t len, uint8_t dir);
typedef void (*u8g2_draw_ll_hvline_cb)(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, u8g2_uint_t len, uint8_t dir);
typedef uint8_t (*u8g2_get_kerning_cb)(u8g2_t *u8g2, uint16_t e1, uint16_t e2);

struct _u8g2_font_info_t {
 uint8_t glyph_cnt;
 uint8_t bbx_mode;
 uint8_t bits_per_0;
 uint8_t bits_per_1;
 uint8_t bits_per_char_width;
 uint8_t bits_per_char_height;
 uint8_t bits_per_char_x;
 uint8_t bits_per_char_y;
 uint8_t bits_per_delta_x;
 int8_t max_char_width;
 int8_t max_char_height;
 int8_t x_offset;
 int8_t y_offset;
 int8_t ascent_A;
 int8_t descent_g;
 int8_t ascent_para;
 int8_t descent_para;
 uint16_t start_pos_upper_A;
 uint16_t start_pos_lower_a;
 uint16_t start_pos_unicode;
};

typedef struct _u8g2_font_info_t u8g2_font_info_t;

struct _u8g2_font_decode_t {
 const uint8_t *decode_ptr;
 u8g2_uint_t target_x;
 u8g2_uint_t target_y;
 int8_t x;
 int8_t y;
 int8_t glyph_width;
 int8_t glyph_height;
 uint8_t decode_bit_pos;
 uint8_t is_transparent;
 uint8_t fg_color;
 uint8_t bg_color;
 uint8_t dir;
};

typedef struct _u8g2_font_decode_t u8g2_font_decode_t;

struct _u8g2_kerning_t {
 uint16_t first_table_cnt;
 uint16_t second_table_cnt;
 const uint16_t *first_encoding_table;
 const uint16_t *index_to_second_table;
 const uint16_t *second_encoding_table;
 const uint8_t *kerning_values;
};

typedef struct _u8g2_kerning_t u8g2_kerning_t;

struct u8g2_cb_struct {
 u8g2_update_dimension_cb update_dimension;
 u8g2_update_page_win_cb update_page_win;
 u8g2_draw_l90_cb draw_l90;
};

typedef u8g2_uint_t (*u8g2_font_calc_vref_fnptr)(u8g2_t *u8g2);

struct u8g2_struct {
 u8x8_t u8x8;
 u8g2_draw_ll_hvline_cb ll_hvline;
 const u8g2_cb_t *cb;
 uint8_t *tile_buf_ptr;
 uint8_t tile_buf_height;
 uint8_t tile_curr_row;
 u8g2_uint_t pixel_buf_width;
 u8g2_uint_t pixel_buf_height;
 u8g2_uint_t pixel_curr_row;
 u8g2_uint_t buf_y0;
 u8g2_uint_t buf_y1;
 u8g2_uint_t width;
 u8g2_uint_t height;
 u8g2_uint_t user_x0;
 u8g2_uint_t user_x1;
 u8g2_uint_t user_y0;
 u8g2_uint_t user_y1;
 u8g2_uint_t clip_x0;
 u8g2_uint_t clip_x1;
 u8g2_uint_t clip_y0;
 u8g2_uint_t clip_y1;
 const uint8_t *font;
 u8g2_font_calc_vref_fnptr font_calc_vref;
 u8g2_font_decode_t font_decode;
 u8g2_font_info_t font_info;
 uint8_t is_page_clip_window_intersection;
 uint8_t font_height_mode;
 int8_t font_ref_ascent;
 int8_t font_ref_descent;
 int8_t glyph_x_offset;
 uint8_t bitmap_transparency;
 uint8_t draw_color;
 uint8_t is_auto_page_clear;
};

#define u8g2_GetU8x8(u8g2) ((u8x8_t *)(u8g2))

void u8g2_SetMaxClipWindow(u8g2_t *u8g2);
void u8g2_SetClipWindow(u8g2_t *u8g2, u8g2_uint_t clip_x0, u8g2_uint_t clip_y0, u8g2_uint_t clip_x1, u8g2_uint_t clip_y1 );
void u8g2_SetupBuffer(u8g2_t *u8g2, uint8_t *buf, uint8_t tile_buf_height, u8g2_draw_ll_hvline_cb ll_hvline_cb, const u8g2_cb_t *u8g2_cb);
void u8g2_SetDisplayRotation(u8g2_t *u8g2, const u8g2_cb_t *u8g2_cb);

extern const u8g2_cb_t u8g2_cb_r0;
extern const u8g2_cb_t u8g2_cb_r1;
extern const u8g2_cb_t u8g2_cb_r2;
extern const u8g2_cb_t u8g2_cb_r3;
extern const u8g2_cb_t u8g2_cb_mirror;
extern const u8g2_cb_t u8g2_cb_mirror_vertical;

#define U8G2_R0 (&u8g2_cb_r0)
#define U8G2_R1 (&u8g2_cb_r1)
#define U8G2_R2 (&u8g2_cb_r2)
#define U8G2_R3 (&u8g2_cb_r3)
#define U8G2_MIRROR (&u8g2_cb_mirror)
#define U8G2_MIRROR_VERTICAL (&u8g2_cb_mirror_vertical)

void u8g2_SetMaxClipWindow(u8g2_t *u8g2);
void u8g2_SetClipWindow(u8g2_t *u8g2, u8g2_uint_t clip_x0, u8g2_uint_t clip_y0, u8g2_uint_t clip_x1, u8g2_uint_t clip_y1 );
void u8g2_SetupBuffer(u8g2_t *u8g2, uint8_t *buf, uint8_t tile_buf_height, u8g2_draw_ll_hvline_cb ll_hvline_cb, const u8g2_cb_t *u8g2_cb);
void u8g2_SetDisplayRotation(u8g2_t *u8g2, const u8g2_cb_t *u8g2_cb);

#define u8g2_GetDisplayHeight(u8g2) ((u8g2)->height)
#define u8g2_GetDisplayWidth(u8g2) ((u8g2)->width)
#define u8g2_GetDrawColor(u8g2) ((u8g2)->draw_color)
#define u8g2_SetAutoPageClear(u8g2, mode) ((u8g2)->is_auto_page_clear = (mode))

void u8g2_Setup_null(u8g2_t *u8g2, const u8g2_cb_t *rotation, u8x8_msg_cb byte_cb, u8x8_msg_cb gpio_and_delay_cb);

void u8g2_SetFont(u8g2_t *u8g2, const uint8_t *font);
uint8_t u8g2_GetFontAscent(u8g2_t *u8g2);
uint8_t u8g2_GetFontDescent(u8g2_t *u8g2);
uint8_t u8g2_GetMaxCharHeight(u8g2_t *u8g2);
uint8_t u8g2_GetMaxCharWidth(u8g2_t *u8g2);
uint8_t u8g2_GetStrWidth(u8g2_t *u8g2, const char *str);

void u8g2_ClearDisplay(u8g2_t *u8g2);
void u8g2_ClearBuffer(u8g2_t *u8g2);
uint8_t u8g2_SendBuffer(u8g2_t *u8g2);

void u8g2_DrawPixel(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y);
void u8g2_DrawHLine(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, u8g2_uint_t len);
void u8g2_DrawVLine(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, u8g2_uint_t len);
void u8g2_DrawLine(u8g2_t *u8g2, u8g2_uint_t x1, u8g2_uint_t y1, u8g2_uint_t x2, u8g2_uint_t y2);
void u8g2_DrawBox(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, u8g2_uint_t w, u8g2_uint_t h);
void u8g2_DrawFrame(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, u8g2_uint_t w, u8g2_uint_t h);
void u8g2_DrawRBox(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, u8g2_uint_t w, u8g2_uint_t h, u8g2_uint_t r);
void u8g2_DrawRFrame(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, u8g2_uint_t w, u8g2_uint_t h, u8g2_uint_t r);
uint8_t u8g2_DrawGlyph(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, uint16_t encoding);
uint8_t u8g2_DrawString(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, const char *str);
uint8_t u8g2_DrawUTF8(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, const char *str);
uint8_t u8g2_DrawExtUTF8(u8g2_t *u8g2, u8g2_uint_t x, u8g2_uint_t y, uint8_t to_left, const void *str);

#endif