/* u8x8.h Universal 8bit Graphics Library (https://github.com/olikraus/u8g2/) Copyright (c) 2016, olikraus@gmail.com All rights reserved. Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met: * Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer. * Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution. THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. */

#ifndef U8X8_H
#define U8X8_H

#include <stdint.h>
#include <stddef.h>

#define U8X8_WITH_SET_CONTRAST
#define U8X8_USE_LARGE_FONTS

#ifdef __GNUC__
#define U8X8_NOINLINE __attribute__((noinline))
#define U8X8_SECTION(name) __attribute__ ((section (name)))
#else
#define U8X8_SECTION(name)
#define U8X8_NOINLINE
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct u8x8_struct u8x8_t;
typedef struct u8x8_display_info_struct u8x8_display_info_t;
typedef struct u8x8_tile_struct u8x8_tile_t;
typedef uint8_t (*u8x8_msg_cb)(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr);
typedef uint16_t (*u8x8_char_cb)(u8x8_t *u8x8, uint8_t b);

struct u8x8_tile_struct {
 uint8_t *tile_ptr;
 uint8_t cnt;
 uint8_t x_pos;
 uint8_t y_pos;
};

struct u8x8_display_info_struct {
 uint8_t chip_enable_level;
 uint8_t chip_disable_level;
 uint8_t post_chip_enable_wait_ns;
 uint8_t pre_chip_disable_wait_ns;
 uint8_t reset_pulse_width_ms;
 uint8_t post_reset_wait_ms;
 uint8_t sda_setup_time_ns;
 uint8_t sck_pulse_width_ns;
 uint32_t sck_clock_hz;
 uint8_t spi_mode;
 uint8_t i2c_bus_clock_100kHz;
 uint8_t data_setup_time_ns;
 uint8_t write_pulse_width_ns;
 uint8_t tile_width;
 uint8_t tile_height;
 uint8_t default_x_offset;
 uint8_t flipmode_x_offset;
 uint16_t pixel_width;
 uint16_t pixel_height;
};

#define U8X8_PIN_NONE 255
#define U8X8_PIN_OUTPUT_CNT 16
#define U8X8_PIN_INPUT_CNT 6

#define U8X8_PIN_D0 0
#define U8X8_PIN_SPI_CLOCK 0
#define U8X8_PIN_D1 1
#define U8X8_PIN_SPI_DATA 1
#define U8X8_PIN_D2 2
#define U8X8_PIN_D3 3
#define U8X8_PIN_D4 4
#define U8X8_PIN_D5 5
#define U8X8_PIN_D6 6
#define U8X8_PIN_D7 7
#define U8X8_PIN_E 8
#define U8X8_PIN_CS 9
#define U8X8_PIN_DC 10
#define U8X8_PIN_RESET 11
#define U8X8_PIN_I2C_CLOCK 12
#define U8X8_PIN_I2C_DATA 13
#define U8X8_PIN_CS1 14
#define U8X8_PIN_CS2 15
#define U8X8_PIN_MENU_SELECT 16
#define U8X8_PIN_MENU_NEXT 17
#define U8X8_PIN_MENU_PREV 18
#define U8X8_PIN_MENU_HOME 19
#define U8X8_PIN_MENU_UP 20
#define U8X8_PIN_MENU_DOWN 21

struct u8x8_struct {
 const u8x8_display_info_t *display_info;
 u8x8_char_cb next_cb;
 u8x8_msg_cb display_cb;
 u8x8_msg_cb cad_cb;
 u8x8_msg_cb byte_cb;
 u8x8_msg_cb gpio_and_delay_cb;
 uint32_t bus_clock;
 const uint8_t *font;
 uint16_t encoding;
 uint8_t x_offset;
 uint8_t is_font_inverse_mode;
 uint8_t i2c_address;
 uint8_t i2c_started;
 uint8_t utf8_state;
 uint8_t gpio_result;
 uint8_t debounce_default_pin_state;
 uint8_t debounce_last_pin_state;
 uint8_t debounce_state;
 uint8_t debounce_result_msg;
 const uint8_t *tiles;
 void *user_ptr;
 uint8_t pins[U8X8_PIN_OUTPUT_CNT + U8X8_PIN_INPUT_CNT];
};

#define u8x8_GetU8x8(u8x8) (u8x8)
#define u8x8_GetCols(u8x8) ((u8x8)->display_info->tile_width)
#define u8x8_GetRows(u8x8) ((u8x8)->display_info->tile_height)
#define u8x8_GetI2CAddress(u8x8) ((u8x8)->i2c_address)
#define u8x8_SetI2CAddress(u8x8, address) ((u8x8)->i2c_address = (address))
#define u8x8_SetGPIOResult(u8x8, val) ((u8x8)->gpio_result = (val))

#define u8x8_SetPin(u8x8,pin,val) (u8x8)->pins[pin] = (val)
#define u8x8_SetMenuSelectPin(u8x8, val) u8x8_SetPin((u8x8),U8X8_PIN_MENU_SELECT,(val))
#define u8x8_SetMenuNextPin(u8x8, val) u8x8_SetPin((u8x8),U8X8_PIN_MENU_NEXT,(val))
#define u8x8_SetMenuPrevPin(u8x8, val) u8x8_SetPin((u8x8),U8X8_PIN_MENU_PREV,(val))
#define u8x8_SetMenuHomePin(u8x8, val) u8x8_SetPin((u8x8),U8X8_PIN_MENU_HOME,(val))
#define u8x8_SetMenuUpPin(u8x8, val) u8x8_SetPin((u8x8),U8X8_PIN_MENU_UP,(val))
#define u8x8_SetMenuDownPin(u8x8, val) u8x8_SetPin((u8x8),U8X8_PIN_MENU_DOWN,(val))

#define U8X8_MSG_DISPLAY_SETUP_MEMORY 9
#define U8X8_MSG_DISPLAY_INIT 10
#define U8X8_MSG_DISPLAY_SET_POWER_SAVE 11
#define U8X8_MSG_DISPLAY_SET_FLIP_MODE 13
#define U8X8_MSG_DISPLAY_SET_CONTRAST 14
#define U8X8_MSG_DISPLAY_DRAW_TILE 15
#define U8X8_MSG_DISPLAY_REFRESH 16

#define U8X8_MSG_CAD_INIT 20
#define U8X8_MSG_CAD_SEND_CMD 21
#define U8X8_MSG_CAD_SEND_ARG 22
#define U8X8_MSG_CAD_SEND_DATA 23
#define U8X8_MSG_CAD_START_TRANSFER 24
#define U8X8_MSG_CAD_END_TRANSFER 25

#define U8X8_MSG_BYTE_INIT U8X8_MSG_CAD_INIT
#define U8X8_MSG_BYTE_SET_DC 32
#define U8X8_MSG_BYTE_SEND U8X8_MSG_CAD_SEND_DATA
#define U8X8_MSG_BYTE_START_TRANSFER U8X8_MSG_CAD_START_TRANSFER
#define U8X8_MSG_BYTE_END_TRANSFER U8X8_MSG_CAD_END_TRANSFER

#define U8X8_MSG_GPIO_AND_DELAY_INIT 40
#define U8X8_MSG_DELAY_MILLI 41
#define U8X8_MSG_DELAY_10MICRO 42
#define U8X8_MSG_DELAY_100NANO 43
#define U8X8_MSG_DELAY_NANO 44
#define U8X8_MSG_DELAY_I2C 45
#define U8X8_MSG_GPIO(x) (64+(x))

#define U8X8_MSG_GPIO_D0 U8X8_MSG_GPIO(U8X8_PIN_D0)
#define U8X8_MSG_GPIO_SPI_CLOCK U8X8_MSG_GPIO(U8X8_PIN_SPI_CLOCK)
#define U8X8_MSG_GPIO_D1 U8X8_MSG_GPIO(U8X8_PIN_D1)
#define U8X8_MSG_GPIO_SPI_DATA U8X8_MSG_GPIO(U8X8_PIN_SPI_DATA)
#define U8X8_MSG_GPIO_D2 U8X8_MSG_GPIO(U8X8_PIN_D2)
#define U8X8_MSG_GPIO_D3 U8X8_MSG_GPIO(U8X8_PIN_D3)
#define U8X8_MSG_GPIO_D4 U8X8_MSG_GPIO(U8X8_PIN_D4)
#define U8X8_MSG_GPIO_D5 U8X8_MSG_GPIO(U8X8_PIN_D5)
#define U8X8_MSG_GPIO_D6 U8X8_MSG_GPIO(U8X8_PIN_D6)
#define U8X8_MSG_GPIO_D7 U8X8_MSG_GPIO(U8X8_PIN_D7)
#define U8X8_MSG_GPIO_E U8X8_MSG_GPIO(U8X8_PIN_E)
#define U8X8_MSG_GPIO_CS U8X8_MSG_GPIO(U8X8_PIN_CS)
#define U8X8_MSG_GPIO_DC U8X8_MSG_GPIO(U8X8_PIN_DC)
#define U8X8_MSG_GPIO_RESET U8X8_MSG_GPIO(U8X8_PIN_RESET)
#define U8X8_MSG_GPIO_I2C_CLOCK U8X8_MSG_GPIO(U8X8_PIN_I2C_CLOCK)
#define U8X8_MSG_GPIO_I2C_DATA U8X8_MSG_GPIO(U8X8_PIN_I2C_DATA)
#define U8X8_MSG_GPIO_CS1 U8X8_MSG_GPIO(U8X8_PIN_CS1)
#define U8X8_MSG_GPIO_CS2 U8X8_MSG_GPIO(U8X8_PIN_CS2)
#define U8X8_MSG_GPIO_MENU_SELECT U8X8_MSG_GPIO(U8X8_PIN_MENU_SELECT)
#define U8X8_MSG_GPIO_MENU_NEXT U8X8_MSG_GPIO(U8X8_PIN_MENU_NEXT)
#define U8X8_MSG_GPIO_MENU_PREV U8X8_MSG_GPIO(U8X8_PIN_MENU_PREV)
#define U8X8_MSG_GPIO_MENU_HOME U8X8_MSG_GPIO(U8X8_PIN_MENU_HOME)
#define U8X8_MSG_GPIO_MENU_UP U8X8_MSG_GPIO(U8X8_PIN_MENU_UP)
#define U8X8_MSG_GPIO_MENU_DOWN U8X8_MSG_GPIO(U8X8_PIN_MENU_DOWN)

#ifdef __cplusplus
}
#endif

#endif