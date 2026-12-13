// display_config.h
#pragma once
#ifndef DISPLAYS_CONFIG_H
#define DISPLAYS_CONFIG_H
#include <Arduino_GFX_Library.h>
#include "i2c.h"

struct DisplayConfig
{
    const char *name;

    uint32_t hsync_pulse_width;
    uint32_t hsync_back_porch;
    uint32_t hsync_front_porch;
    uint32_t vsync_pulse_width;
    uint32_t vsync_back_porch;
    uint32_t vsync_front_porch;
    uint32_t prefer_speed;
    uint32_t lane_bit_rate;

    uint16_t width;
    uint16_t height;
    int8_t rotation;
    bool auto_flush;
    int8_t rst_pin;

    const lcd_init_cmd_t *init_cmds;
    size_t init_cmds_size;

    uint8_t i2c_address;
    int8_t i2c_sda_pin;
    int8_t i2c_scl_pin;
    uint32_t i2c_clock_speed;
    const uint8_t (*i2c_init_seq)[2];
    size_t i2c_init_seq_size;
};

#define SCREEN_28_1_DSI_NOTOUCH_A 1
#define SCREEN_8_DSI_TOUCH_A 2
#define SCREEN_8_DSI_TOUCH_B 3
#define SCREEN_7_DSI_TOUCH_A 4
#define SCREEN_2_8_DSI_TOUCH_A 5


#ifndef CURRENT_SCREEN
#define CURRENT_SCREEN SCREEN_28_1_DSI_NOTOUCH_A
#endif


#if CURRENT_SCREEN == SCREEN_28_1_DSI_NOTOUCH_A
static const lcd_init_cmd_t vendor_specific_init_default[] = {
    { 0xFF, (uint8_t[]){0x77, 0x01, 0x00, 0x00, 0x13},5, 0},
  // Unknown
  { 0xEF, (uint8_t[]){0x08},1, 0},
  // Command2 BK0 Selection: Disable the BK function of Command2
  { 0xFF, (uint8_t[]){0x77, 0x01, 0x00, 0x00, 0x10},5, 0},
  // Display Line Setting
  { 0xC0, (uint8_t[]){0x4f, 0x00},2, 0},
  // Porch Control
  { 0xC1, (uint8_t[]){0x10, 0x0c},2, 0},
  // Inversion selection & Frame Rate Control
  { 0xC2, (uint8_t[]){0x07, 0x14},2, 0},
  // Unknown
  { 0xCC, (uint8_t[]){0x10}, 1,0},
  // Positive Voltage Gamma Control
  { 0xB0, (uint8_t[]){0x0a, 0x18, 0x1e, 0x12, 0x16, 0x0c, 0x0e, 0x0d, 0x0c,0x29, 0x06, 0x14, 0x13, 0x29, 0x33, 0x1c},16, 0},
  // Negative Voltage Gamma Control
  { 0xB1, (uint8_t[]){0x0a, 0x19, 0x21, 0x0a, 0x0c, 0x00, 0x0c, 0x03, 0x03,0x23, 0x01, 0x0e, 0x0c, 0x27, 0x2b, 0x1c},16, 0},

  // Command2 BK1 Selection: Enable the BK function of Command2
  { 0xFF, (uint8_t[]){0x77, 0x01, 0x00, 0x00, 0x11},5, 0},
  // Vop Amplitude setting
  { 0xB0, (uint8_t[]){0x5d},1, 0},
  // VCOM amplitude setting
  { 0xB1, (uint8_t[]){0x61},1, 0},
  // VGH Voltage setting
  { 0xB2, (uint8_t[]){0x84},1, 0},
  // TEST Command Setting
  { 0xB3, (uint8_t[]){0x80},1, 0},
  // VGL Voltage setting
  { 0xB5, (uint8_t[]){0x4d},1, 0},
  // Power Control 1
  { 0xB7, (uint8_t[]){0x85},1, 0},
  // Power Control 2
  { 0xB8, (uint8_t[]){0x20},1, 0},
  // Source pre_drive timing set1
  { 0xC1, (uint8_t[]){0x78},1, 0},
  // Source EQ2 Setting
  { 0xC2, (uint8_t[]){0x78},1, 0},
  // MIPI Setting 1
  { 0xD0, (uint8_t[]){0x88},1, 0},
  // GIP Code
  { 0xE0, (uint8_t[]){0x00, 0x00, 0x02},3, 0},
  { 0xE1, (uint8_t[]){0x06, 0xa0, 0x08, 0xa0, 0x05, 0xa0, 0x07, 0xa0, 0x00,0x44, 0x44}, 11,0},
  { 0xE2, (uint8_t[]){0x20, 0x20, 0x44, 0x44, 0x96, 0xa0, 0x00, 0x00, 0x96,0xa0, 0x00, 0x00}, 12,0},
  { 0xE3, (uint8_t[]){0x00, 0x00, 0x22, 0x22},4, 0},
  { 0xE4, (uint8_t[]){0x44, 0x44},2, 0},
  { 0xE5, (uint8_t[]){0x0d, 0x91, 0xa0, 0xa0, 0x0f, 0x93, 0xa0, 0xa0, 0x09,0x8d, 0xa0, 0xa0, 0x0b, 0x8f, 0xa0, 0xa0},16, 0},
  { 0xE6, (uint8_t[]){0x00, 0x00, 0x22, 0x22},4, 0},
  { 0xE7, (uint8_t[]){0x44, 0x44}, 2,0},
  { 0xE8, (uint8_t[]){0x0c, 0x90, 0xa0, 0xa0, 0x0e, 0x92, 0xa0, 0xa0, 0x08,0x8c, 0xa0, 0xa0, 0x0a, 0x8e, 0xa0, 0xa0},16, 0},
  { 0xE9, (uint8_t[]){0x36, 0x00}, 2,0},
  { 0xEB, (uint8_t[]){0x00, 0x01, 0xe4, 0xe4, 0x44, 0x88, 0x40},7, 0},
  { 0xED, (uint8_t[]){0xff, 0x45, 0x67, 0xfa, 0x01, 0x2b, 0xcf, 0xff, 0xff,0xfc, 0xb2, 0x10, 0xaf, 0x76, 0x54, 0xff},16, 0},
  { 0xEF, (uint8_t[]){0x10, 0x0d, 0x04, 0x08, 0x3f, 0x1f}, 6,0},
    
  // disable Command2
  { 0xFF, (uint8_t[]){0x77, 0x01, 0x00, 0x00, 0x00},5, 0},
  //add
  { 0x11, (uint8_t[]){0x00},1, 120}, // Sleep out, delay 120ms
    // enable Command2
  {0x29, (uint8_t[]){0x00},1, 20} // Display on, delay 20ms
};
static const uint8_t i2c_init_seq_default[][2] = {
    {0x95, 0x11},
    {0x95, 0x17},
    {0x96, 0x00},
    {0x96, 0xFF}};
	
const DisplayConfig SCREEN_DEFAULT = {
    .name = "2.8-DSI-NOTOUCH-A",
    .hsync_pulse_width = 10,
    .hsync_back_porch = 30,
    .hsync_front_porch = 30,
    .vsync_pulse_width = 8,
    .vsync_back_porch = 50,
    .vsync_front_porch = 50,
    .prefer_speed = 10000000, //25
    .lane_bit_rate = 1000, //700
    .width = 480,
    .height = 640,
    .rotation = 0,
    .auto_flush = true,
    .rst_pin = -1,
    .init_cmds = vendor_specific_init_default,
    .init_cmds_size = sizeof(vendor_specific_init_default) / sizeof(lcd_init_cmd_t),
    .i2c_address = 0x41,
    .i2c_sda_pin = 7,
    .i2c_scl_pin = 8,
    .i2c_clock_speed = 100000,
    .i2c_init_seq = i2c_init_seq_default,
    .i2c_init_seq_size = sizeof(i2c_init_seq_default) / (2 * sizeof(uint8_t))};

#elif CURRENT_SCREEN == SCREEN_8_DSI_TOUCH_A

static const lcd_init_cmd_t vendor_specific_init_default[] = {
    {0xE0, (uint8_t[]){0x00}, 1, 0},
    {0xE1, (uint8_t[]){0x93}, 1, 0},
    {0xE2, (uint8_t[]){0x65}, 1, 0},
    {0xE3, (uint8_t[]){0xF8}, 1, 0},
    {0x80, (uint8_t[]){0x01}, 1, 0}, // 0X03：4-LANE;0X02：3-LANE;0X01:2-LANE

    {0xE0, (uint8_t[]){0x01}, 1, 0},
    {0x00, (uint8_t[]){0x00}, 1, 0},
    {0x01, (uint8_t[]){0x4E}, 1, 0},
    {0x03, (uint8_t[]){0x00}, 1, 0},
    {0x04, (uint8_t[]){0x65}, 1, 0},

    {0x0C, (uint8_t[]){0x74}, 1, 0},

    {0x17, (uint8_t[]){0x00}, 1, 0},
    {0x18, (uint8_t[]){0xB7}, 1, 0},
    {0x19, (uint8_t[]){0x00}, 1, 0},
    {0x1A, (uint8_t[]){0x00}, 1, 0},
    {0x1B, (uint8_t[]){0xB7}, 1, 0},
    {0x1C, (uint8_t[]){0x00}, 1, 0},

    {0x24, (uint8_t[]){0xFE}, 1, 0},

    {0x37, (uint8_t[]){0x19}, 1, 0},

    {0x38, (uint8_t[]){0x05}, 1, 0},
    {0x39, (uint8_t[]){0x00}, 1, 0},
    {0x3A, (uint8_t[]){0x01}, 1, 0},
    {0x3B, (uint8_t[]){0x01}, 1, 0},
    {0x3C, (uint8_t[]){0x70}, 1, 0},
    {0x3D, (uint8_t[]){0xFF}, 1, 0},
    {0x3E, (uint8_t[]){0xFF}, 1, 0},
    {0x3F, (uint8_t[]){0xFF}, 1, 0},

    {0x40, (uint8_t[]){0x06}, 1, 0},
    {0x41, (uint8_t[]){0xA0}, 1, 0},
    {0x43, (uint8_t[]){0x1E}, 1, 0},
    {0x44, (uint8_t[]){0x0F}, 1, 0},
    {0x45, (uint8_t[]){0x28}, 1, 0},
    {0x4B, (uint8_t[]){0x04}, 1, 0},

    //{0x4A, (uint8_t[]){0x35}, 1, 0},//bist

    {0x55, (uint8_t[]){0x02}, 1, 0},
    {0x56, (uint8_t[]){0x01}, 1, 0},
    {0x57, (uint8_t[]){0xA9}, 1, 0},
    {0x58, (uint8_t[]){0x0A}, 1, 0},
    {0x59, (uint8_t[]){0x0A}, 1, 0},
    {0x5A, (uint8_t[]){0x37}, 1, 0},
    {0x5B, (uint8_t[]){0x19}, 1, 0},

    {0x5D, (uint8_t[]){0x78}, 1, 0},
    {0x5E, (uint8_t[]){0x63}, 1, 0},
    {0x5F, (uint8_t[]){0x54}, 1, 0},
    {0x60, (uint8_t[]){0x49}, 1, 0},
    {0x61, (uint8_t[]){0x45}, 1, 0},
    {0x62, (uint8_t[]){0x38}, 1, 0},
    {0x63, (uint8_t[]){0x3D}, 1, 0},
    {0x64, (uint8_t[]){0x28}, 1, 0},
    {0x65, (uint8_t[]){0x43}, 1, 0},
    {0x66, (uint8_t[]){0x41}, 1, 0},
    {0x67, (uint8_t[]){0x43}, 1, 0},
    {0x68, (uint8_t[]){0x62}, 1, 0},
    {0x69, (uint8_t[]){0x50}, 1, 0},
    {0x6A, (uint8_t[]){0x57}, 1, 0},
    {0x6B, (uint8_t[]){0x49}, 1, 0},
    {0x6C, (uint8_t[]){0x44}, 1, 0},
    {0x6D, (uint8_t[]){0x37}, 1, 0},
    {0x6E, (uint8_t[]){0x23}, 1, 0},
    {0x6F, (uint8_t[]){0x10}, 1, 0},
    {0x70, (uint8_t[]){0x78}, 1, 0},
    {0x71, (uint8_t[]){0x63}, 1, 0},
    {0x72, (uint8_t[]){0x54}, 1, 0},
    {0x73, (uint8_t[]){0x49}, 1, 0},
    {0x74, (uint8_t[]){0x45}, 1, 0},
    {0x75, (uint8_t[]){0x38}, 1, 0},
    {0x76, (uint8_t[]){0x3D}, 1, 0},
    {0x77, (uint8_t[]){0x28}, 1, 0},
    {0x78, (uint8_t[]){0x43}, 1, 0},
    {0x79, (uint8_t[]){0x41}, 1, 0},
    {0x7A, (uint8_t[]){0x43}, 1, 0},
    {0x7B, (uint8_t[]){0x62}, 1, 0},
    {0x7C, (uint8_t[]){0x50}, 1, 0},
    {0x7D, (uint8_t[]){0x57}, 1, 0},
    {0x7E, (uint8_t[]){0x49}, 1, 0},
    {0x7F, (uint8_t[]){0x44}, 1, 0},
    {0x80, (uint8_t[]){0x37}, 1, 0},
    {0x81, (uint8_t[]){0x23}, 1, 0},
    {0x82, (uint8_t[]){0x10}, 1, 0},

    {0xE0, (uint8_t[]){0x02}, 1, 0},
    {0x00, (uint8_t[]){0x47}, 1, 0},
    {0x01, (uint8_t[]){0x47}, 1, 0},
    {0x02, (uint8_t[]){0x45}, 1, 0},
    {0x03, (uint8_t[]){0x45}, 1, 0},
    {0x04, (uint8_t[]){0x4B}, 1, 0},
    {0x05, (uint8_t[]){0x4B}, 1, 0},
    {0x06, (uint8_t[]){0x49}, 1, 0},
    {0x07, (uint8_t[]){0x49}, 1, 0},
    {0x08, (uint8_t[]){0x41}, 1, 0},
    {0x09, (uint8_t[]){0x1F}, 1, 0},
    {0x0A, (uint8_t[]){0x1F}, 1, 0},
    {0x0B, (uint8_t[]){0x1F}, 1, 0},
    {0x0C, (uint8_t[]){0x1F}, 1, 0},
    {0x0D, (uint8_t[]){0x1F}, 1, 0},
    {0x0E, (uint8_t[]){0x1F}, 1, 0},
    {0x0F, (uint8_t[]){0x5F}, 1, 0},
    {0x10, (uint8_t[]){0x5F}, 1, 0},
    {0x11, (uint8_t[]){0x57}, 1, 0},
    {0x12, (uint8_t[]){0x77}, 1, 0},
    {0x13, (uint8_t[]){0x35}, 1, 0},
    {0x14, (uint8_t[]){0x1F}, 1, 0},
    {0x15, (uint8_t[]){0x1F}, 1, 0},

    {0x16, (uint8_t[]){0x46}, 1, 0},
    {0x17, (uint8_t[]){0x46}, 1, 0},
    {0x18, (uint8_t[]){0x44}, 1, 0},
    {0x19, (uint8_t[]){0x44}, 1, 0},
    {0x1A, (uint8_t[]){0x4A}, 1, 0},
    {0x1B, (uint8_t[]){0x4A}, 1, 0},
    {0x1C, (uint8_t[]){0x48}, 1, 0},
    {0x1D, (uint8_t[]){0x48}, 1, 0},
    {0x1E, (uint8_t[]){0x40}, 1, 0},
    {0x1F, (uint8_t[]){0x1F}, 1, 0},
    {0x20, (uint8_t[]){0x1F}, 1, 0},
    {0x21, (uint8_t[]){0x1F}, 1, 0},
    {0x22, (uint8_t[]){0x1F}, 1, 0},
    {0x23, (uint8_t[]){0x1F}, 1, 0},
    {0x24, (uint8_t[]){0x1F}, 1, 0},
    {0x25, (uint8_t[]){0x5F}, 1, 0},
    {0x26, (uint8_t[]){0x5F}, 1, 0},
    {0x27, (uint8_t[]){0x57}, 1, 0},
    {0x28, (uint8_t[]){0x77}, 1, 0},
    {0x29, (uint8_t[]){0x35}, 1, 0},
    {0x2A, (uint8_t[]){0x1F}, 1, 0},
    {0x2B, (uint8_t[]){0x1F}, 1, 0},

    {0x58, (uint8_t[]){0x40}, 1, 0},
    {0x59, (uint8_t[]){0x00}, 1, 0},
    {0x5A, (uint8_t[]){0x00}, 1, 0},
    {0x5B, (uint8_t[]){0x10}, 1, 0},
    {0x5C, (uint8_t[]){0x06}, 1, 0},
    {0x5D, (uint8_t[]){0x40}, 1, 0},
    {0x5E, (uint8_t[]){0x01}, 1, 0},
    {0x5F, (uint8_t[]){0x02}, 1, 0},
    {0x60, (uint8_t[]){0x30}, 1, 0},
    {0x61, (uint8_t[]){0x01}, 1, 0},
    {0x62, (uint8_t[]){0x02}, 1, 0},
    {0x63, (uint8_t[]){0x03}, 1, 0},
    {0x64, (uint8_t[]){0x6B}, 1, 0},
    {0x65, (uint8_t[]){0x05}, 1, 0},
    {0x66, (uint8_t[]){0x0C}, 1, 0},
    {0x67, (uint8_t[]){0x73}, 1, 0},
    {0x68, (uint8_t[]){0x09}, 1, 0},
    {0x69, (uint8_t[]){0x03}, 1, 0},
    {0x6A, (uint8_t[]){0x56}, 1, 0},
    {0x6B, (uint8_t[]){0x08}, 1, 0},
    {0x6C, (uint8_t[]){0x00}, 1, 0},
    {0x6D, (uint8_t[]){0x04}, 1, 0},
    {0x6E, (uint8_t[]){0x04}, 1, 0},
    {0x6F, (uint8_t[]){0x88}, 1, 0},
    {0x70, (uint8_t[]){0x00}, 1, 0},
    {0x71, (uint8_t[]){0x00}, 1, 0},
    {0x72, (uint8_t[]){0x06}, 1, 0},
    {0x73, (uint8_t[]){0x7B}, 1, 0},
    {0x74, (uint8_t[]){0x00}, 1, 0},
    {0x75, (uint8_t[]){0xF8}, 1, 0},
    {0x76, (uint8_t[]){0x00}, 1, 0},
    {0x77, (uint8_t[]){0xD5}, 1, 0},
    {0x78, (uint8_t[]){0x2E}, 1, 0},
    {0x79, (uint8_t[]){0x12}, 1, 0},
    {0x7A, (uint8_t[]){0x03}, 1, 0},
    {0x7B, (uint8_t[]){0x00}, 1, 0},
    {0x7C, (uint8_t[]){0x00}, 1, 0},
    {0x7D, (uint8_t[]){0x03}, 1, 0},
    {0x7E, (uint8_t[]){0x7B}, 1, 0},

    {0xE0, (uint8_t[]){0x04}, 1, 0},
    {0x00, (uint8_t[]){0x0E}, 1, 0},
    {0x02, (uint8_t[]){0xB3}, 1, 0},
    {0x09, (uint8_t[]){0x60}, 1, 0},
    {0x0E, (uint8_t[]){0x2A}, 1, 0},
    {0x36, (uint8_t[]){0x59}, 1, 0},
    {0x37, (uint8_t[]){0x58}, 1, 0}, // A133
    {0x2B, (uint8_t[]){0x0F}, 1, 0}, // A133

    {0xE0, (uint8_t[]){0x00}, 1, 0},

    {0x11, (uint8_t[]){0x00}, 1, 120},

    {0x29, (uint8_t[]){0x00}, 1, 20},

    {0x35, (uint8_t[]){0x00}, 1, 0},
};

static const uint8_t i2c_init_seq_default[][2] = {
    {0x95, 0x11},
    {0x95, 0x17},
    {0x96, 0x00},
    {0x96, 0xFF}};

const DisplayConfig SCREEN_DEFAULT = {
    .name = "8-DSI-TOUCH-A",
    .hsync_pulse_width = 20,
    .hsync_back_porch = 20,
    .hsync_front_porch = 40,
    .vsync_pulse_width = 4,
    .vsync_back_porch = 12,
    .vsync_front_porch = 30,
    .prefer_speed = 80000000,
    .lane_bit_rate = 1500,
    .width = 800,
    .height = 1280,
    .rotation = 0,
    .auto_flush = true,
    .rst_pin = -1,
    .init_cmds = vendor_specific_init_default,
    .init_cmds_size = sizeof(vendor_specific_init_default) / sizeof(lcd_init_cmd_t),
    .i2c_address = 0x45,
    .i2c_sda_pin = 7,
    .i2c_scl_pin = 8,
    .i2c_clock_speed = 100000,
    .i2c_init_seq = i2c_init_seq_default,
    .i2c_init_seq_size = sizeof(i2c_init_seq_default) / (2 * sizeof(uint8_t))};

#elif CURRENT_SCREEN == SCREEN_8_DSI_TOUCH_B

static const lcd_init_cmd_t vendor_specific_init_default[] = {
    {0x30, (uint8_t []){0x01}, 1, 0},
        {0x78, (uint8_t []){0x49, 0x61, 0x02, 0x00}, 4, 0},
        
        // Page 2 commands  
        {0x30, (uint8_t []){0x02}, 1, 0},
        {0x31, (uint8_t []){0x12}, 1, 0},
        {0x32, (uint8_t []){0x08}, 1, 0},
        {0x33, (uint8_t []){0x3f}, 1, 0},
        {0x3c, (uint8_t []){0x04}, 1, 0},
        {0x3d, (uint8_t []){0x78}, 1, 0},
        {0x3e, (uint8_t []){0x43}, 1, 0},
        {0x3f, (uint8_t []){0x30}, 1, 0},
        {0x42, (uint8_t []){0xa2}, 1, 0},
        {0x43, (uint8_t []){0xf0}, 1, 0},
        {0x44, (uint8_t []){0x01}, 1, 0},
        {0x46, (uint8_t []){0x17}, 1, 0},
        {0x49, (uint8_t []){0xc0}, 1, 0},
        {0x6d, (uint8_t []){0x30}, 1, 0},
        {0x6e, (uint8_t []){0x21}, 1, 0},
        {0x41, (uint8_t []){0x5b, 0x5b, 0x03, 0x03, 0x5b, 0x5b, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03}, 12, 0},
        {0x5a, (uint8_t []){0x00, 0x00, 0x34, 0x34, 0x31, 0x31, 0x23, 0x23, 0x24, 0x24, 0x23}, 11, 0},
        {0x5b, (uint8_t []){0x23, 0x0b, 0x0b, 0x09, 0x09, 0x0f, 0x0f, 0x0d, 0x0d, 0x06, 0x06}, 11, 0},
        {0x5c, (uint8_t []){0x00, 0x00, 0x34, 0x34, 0x31, 0x31, 0x23, 0x23, 0x24, 0x24, 0x23}, 11, 0},
        {0x5d, (uint8_t []){0x23, 0x0a, 0x0a, 0x08, 0x08, 0x0e, 0x0e, 0x0c, 0x0c, 0x05, 0x05}, 11, 0},
        {0x5e, (uint8_t []){0x00, 0x00, 0x31, 0x31, 0x34, 0x34, 0x23, 0x23, 0x24, 0x24, 0x23}, 11, 0},
        {0x5f, (uint8_t []){0x23, 0x0c, 0x0c, 0x0e, 0x0e, 0x08, 0x08, 0x0a, 0x0a, 0x05, 0x05}, 11, 0},
        {0x60, (uint8_t []){0x00, 0x00, 0x31, 0x31, 0x34, 0x34, 0x23, 0x23, 0x24, 0x24, 0x23}, 11, 0},
        {0x61, (uint8_t []){0x23, 0x0d, 0x0d, 0x0f, 0x0f, 0x09, 0x09, 0x0b, 0x0b, 0x06, 0x06}, 11, 0},
        {0x64, (uint8_t []){0xff, 0xff, 0x3f}, 3, 0},
        {0x65, (uint8_t []){0xff, 0xff, 0x3f}, 3, 0},
        {0x6f, (uint8_t []){0x03, 0x00, 0x00}, 3, 0},
        {0x70, (uint8_t []){0x03, 0x00, 0x00}, 3, 0},
        {0x71, (uint8_t []){0x00, 0x00, 0x80}, 3, 0},
        {0x72, (uint8_t []){0x00, 0x00, 0x00}, 3, 0},
        {0x4c, (uint8_t []){0x22, 0x22}, 2, 0},
        {0x73, (uint8_t []){0x2a}, 1, 0},
        {0x4e, (uint8_t []){0x00, 0x00}, 2, 0},
        {0x50, (uint8_t []){0x00, 0x00}, 2, 0},
        {0x55, (uint8_t []){0xff, 0xff}, 2, 0},
        {0x56, (uint8_t []){0xff, 0xff}, 2, 0},
        {0x57, (uint8_t []){0x00, 0x00}, 2, 0},
        {0x58, (uint8_t []){0xff, 0xff}, 2, 0},
        {0x66, (uint8_t []){0xff, 0xff}, 2, 0},
        {0x67, (uint8_t []){0xff, 0xff}, 2, 0},
        {0x4a, (uint8_t []){0x3f}, 1, 0},
        
        // Page 8 commands
        {0x30, (uint8_t []){0x08}, 1, 0},
        {0x31, (uint8_t []){0x65}, 1, 0},
        {0x33, (uint8_t []){0x05}, 1, 0},
        {0x40, (uint8_t []){0x50}, 1, 0},
        {0x41, (uint8_t []){0x80}, 1, 0},
        {0x42, (uint8_t []){0x1a}, 1, 0},
        {0x47, (uint8_t []){0x0a}, 1, 0},
        {0x48, (uint8_t []){0x0d}, 1, 0},
        {0x50, (uint8_t []){0x17}, 1, 0},
        {0x5a, (uint8_t []){0x20}, 1, 0},
        {0x5b, (uint8_t []){0x00}, 1, 0},
        {0x5c, (uint8_t []){0x53}, 1, 0},
        // MIPI 2 lane configuration
        {0x5D, (uint8_t []){0x0D}, 1, 0},
        {0x5F, (uint8_t []){0x01}, 1, 0},
        {0x62, (uint8_t []){0x04}, 1, 0},
        {0x65, (uint8_t []){0x5f}, 1, 0},
        {0x73, (uint8_t []){0x01}, 1, 0},
        
        // Page A commands
        {0x30, (uint8_t []){0x0a}, 1, 0},
        {0x32, (uint8_t []){0xff}, 1, 0},
        {0x33, (uint8_t []){0x28}, 1, 0},
        {0x3f, (uint8_t []){0x53}, 1, 0},
        {0x40, (uint8_t []){0x15}, 1, 0},
        {0x47, (uint8_t []){0x20}, 1, 0},
        {0x48, (uint8_t []){0x80}, 1, 0},
        {0x49, (uint8_t []){0x03}, 1, 0},
        
        // Page B gamma commands
        {0x30, (uint8_t []){0x0b}, 1, 0},
        {0x33, (uint8_t []){0x00, 0x3d}, 2, 0},
        {0x3c, (uint8_t []){0x00, 0xbf}, 2, 0},
        {0x43, (uint8_t []){0xb1}, 1, 0},
        {0x44, (uint8_t []){0x31}, 1, 0},
        {0x3e, (uint8_t []){0x00, 0x10, 0x1e, 0x27, 0x2f}, 5, 0},
        {0x3f, (uint8_t []){0x54, 0x6f, 0x73, 0x7c, 0x77, 0x91, 0x90, 0x99, 0xa8, 0xa5, 0xae, 0xb5, 0xc5, 0xb8}, 14, 0},
        {0x40, (uint8_t []){0x52, 0x52, 0x53, 0x7f, 0x00, 0x10, 0x1e, 0x27, 0x2f}, 9, 0},
        {0x41, (uint8_t []){0x54, 0x6f, 0x73, 0x7c, 0x77, 0x91, 0x98, 0x99, 0xa8, 0xa5, 0xae, 0xb5, 0xc5, 0xb8}, 14, 0},
        {0x42, (uint8_t []){0x52, 0x52, 0x53, 0x7f}, 4, 0},
        {0x45, (uint8_t []){0x70}, 1, 0},
        {0x46, (uint8_t []){0x3b}, 1, 0},
        {0x48, (uint8_t []){0x7c}, 1, 0},
        {0x49, (uint8_t []){0x1e}, 1, 0},
        {0x4a, (uint8_t []){0x3a}, 1, 0},
        
        // Page C commands
        {0x30, (uint8_t []){0x0c}, 1, 0},
        {0x32, (uint8_t []){0x62}, 1, 0},
        {0x71, (uint8_t []){0x77}, 1, 0},
        
        // Page D commands
        {0x30, (uint8_t []){0x0d}, 1, 0},
        {0x4c, (uint8_t []){0x74}, 1, 0},
        
        // Back to page 0
        {0x30, (uint8_t []){0x00}, 1, 0},
        
        // Tearing effect line on
        {0x35, (uint8_t []){0x00}, 1, 0},
        
        // Sleep out and display on
        {0x11, (uint8_t []){0x00}, 1, 120},  // Sleep out - wait 120ms
        {0x29, (uint8_t []){0x00}, 1, 20},   // Display on - wait 20ms
};

static const uint8_t i2c_init_seq_default[][2] = {
    {0x95, 0x11},
    {0x95, 0x17},
    {0x96, 0x00},
    {0x96, 0xFF}};

const DisplayConfig SCREEN_DEFAULT = {
    .name = "8-DSI-TOUCH-B",
    .hsync_pulse_width = 8,
    .hsync_back_porch = 28,
    .hsync_front_porch = 40,
    .vsync_pulse_width = 8,
    .vsync_back_porch = 20,
    .vsync_front_porch = 140,
    .prefer_speed = 80000000,
    .lane_bit_rate = 1500,
    .width = 800,
    .height = 1280,
    .rotation = 0,
    .auto_flush = true,
    .rst_pin = -1,
    .init_cmds = vendor_specific_init_default,
    .init_cmds_size = sizeof(vendor_specific_init_default) / sizeof(lcd_init_cmd_t),
    .i2c_address = 0x45,
    .i2c_sda_pin = 7,
    .i2c_scl_pin = 8,
    .i2c_clock_speed = 100000,
    .i2c_init_seq = i2c_init_seq_default,
    .i2c_init_seq_size = sizeof(i2c_init_seq_default) / (2 * sizeof(uint8_t))};

#elif CURRENT_SCREEN == SCREEN_7_DSI_TOUCH_A

static const lcd_init_cmd_t vendor_specific_init_default[] = {
    {0xFF, (uint8_t[]){0x98, 0x81, 0x03}, 3, 0},
    {0x01, (uint8_t[]){0x00}, 1, 0},
    {0x02, (uint8_t[]){0x00}, 1, 0},
    {0x03, (uint8_t[]){0x73}, 1, 0},
    {0x04, (uint8_t[]){0x00}, 1, 0},
    {0x05, (uint8_t[]){0x00}, 1, 0},
    {0x06, (uint8_t[]){0x0A}, 1, 0},
    {0x07, (uint8_t[]){0x00}, 1, 0},
    {0x08, (uint8_t[]){0x00}, 1, 0},
    {0x09, (uint8_t[]){0x61}, 1, 0},
    {0x0A, (uint8_t[]){0x00}, 1, 0},
    {0x0B, (uint8_t[]){0x00}, 1, 0},
    {0x0C, (uint8_t[]){0x01}, 1, 0},
    {0x0D, (uint8_t[]){0x00}, 1, 0},
    {0x0E, (uint8_t[]){0x00}, 1, 0},
    {0x0F, (uint8_t[]){0x61}, 1, 0},
    {0x10, (uint8_t[]){0x61}, 1, 0},
    {0x11, (uint8_t[]){0x00}, 1, 0},
    {0x12, (uint8_t[]){0x00}, 1, 0},
    {0x13, (uint8_t[]){0x00}, 1, 0},
    {0x14, (uint8_t[]){0x00}, 1, 0},
    {0x15, (uint8_t[]){0x00}, 1, 0},
    {0x16, (uint8_t[]){0x00}, 1, 0},
    {0x17, (uint8_t[]){0x00}, 1, 0},
    {0x18, (uint8_t[]){0x00}, 1, 0},
    {0x19, (uint8_t[]){0x00}, 1, 0},
    {0x1A, (uint8_t[]){0x00}, 1, 0},
    {0x1B, (uint8_t[]){0x00}, 1, 0},
    {0x1C, (uint8_t[]){0x00}, 1, 0},
    {0x1D, (uint8_t[]){0x00}, 1, 0},
    {0x1E, (uint8_t[]){0x40}, 1, 0},
    {0x1F, (uint8_t[]){0x80}, 1, 0},
    {0x20, (uint8_t[]){0x06}, 1, 0},
    {0x21, (uint8_t[]){0x01}, 1, 0},
    {0x22, (uint8_t[]){0x00}, 1, 0},
    {0x23, (uint8_t[]){0x00}, 1, 0},
    {0x24, (uint8_t[]){0x00}, 1, 0},
    {0x25, (uint8_t[]){0x00}, 1, 0},
    {0x26, (uint8_t[]){0x00}, 1, 0},
    {0x27, (uint8_t[]){0x00}, 1, 0},
    {0x28, (uint8_t[]){0x33}, 1, 0},
    {0x29, (uint8_t[]){0x03}, 1, 0},
    {0x2A, (uint8_t[]){0x00}, 1, 0},
    {0x2B, (uint8_t[]){0x00}, 1, 0},
    {0x2C, (uint8_t[]){0x00}, 1, 0},
    {0x2D, (uint8_t[]){0x00}, 1, 0},
    {0x2E, (uint8_t[]){0x00}, 1, 0},
    {0x2F, (uint8_t[]){0x00}, 1, 0},
    {0x30, (uint8_t[]){0x00}, 1, 0},
    {0x31, (uint8_t[]){0x00}, 1, 0},
    {0x32, (uint8_t[]){0x00}, 1, 0},
    {0x33, (uint8_t[]){0x00}, 1, 0},
    {0x34, (uint8_t[]){0x04}, 1, 0},
    {0x35, (uint8_t[]){0x00}, 1, 0},
    {0x36, (uint8_t[]){0x00}, 1, 0},
    {0x37, (uint8_t[]){0x00}, 1, 0},
    {0x38, (uint8_t[]){0x3C}, 1, 0},
    {0x39, (uint8_t[]){0x00}, 1, 0},
    {0x3A, (uint8_t[]){0x00}, 1, 0},
    {0x3B, (uint8_t[]){0x00}, 1, 0},
    {0x3C, (uint8_t[]){0x00}, 1, 0},
    {0x3D, (uint8_t[]){0x00}, 1, 0},
    {0x3E, (uint8_t[]){0x00}, 1, 0},
    {0x3F, (uint8_t[]){0x00}, 1, 0},
    {0x40, (uint8_t[]){0x00}, 1, 0},
    {0x41, (uint8_t[]){0x00}, 1, 0},
    {0x42, (uint8_t[]){0x00}, 1, 0},
    {0x43, (uint8_t[]){0x00}, 1, 0},
    {0x44, (uint8_t[]){0x00}, 1, 0},
    {0x50, (uint8_t[]){0x10}, 1, 0},
    {0x51, (uint8_t[]){0x32}, 1, 0},
    {0x52, (uint8_t[]){0x54}, 1, 0},
    {0x53, (uint8_t[]){0x76}, 1, 0},
    {0x54, (uint8_t[]){0x98}, 1, 0},
    {0x55, (uint8_t[]){0xBA}, 1, 0},
    {0x56, (uint8_t[]){0x10}, 1, 0},
    {0x57, (uint8_t[]){0x32}, 1, 0},
    {0x58, (uint8_t[]){0x54}, 1, 0},
    {0x59, (uint8_t[]){0x76}, 1, 0},
    {0x5A, (uint8_t[]){0x98}, 1, 0},
    {0x5B, (uint8_t[]){0xBA}, 1, 0},
    {0x5C, (uint8_t[]){0xDC}, 1, 0},
    {0x5D, (uint8_t[]){0xFE}, 1, 0},
    {0x5E, (uint8_t[]){0x00}, 1, 0},
    {0x5F, (uint8_t[]){0x0E}, 1, 0},
    {0x60, (uint8_t[]){0x0F}, 1, 0},
    {0x61, (uint8_t[]){0x0C}, 1, 0},
    {0x62, (uint8_t[]){0x0D}, 1, 0},
    {0x63, (uint8_t[]){0x06}, 1, 0},
    {0x64, (uint8_t[]){0x07}, 1, 0},
    {0x65, (uint8_t[]){0x02}, 1, 0},
    {0x66, (uint8_t[]){0x02}, 1, 0},
    {0x67, (uint8_t[]){0x02}, 1, 0},
    {0x68, (uint8_t[]){0x02}, 1, 0},
    {0x69, (uint8_t[]){0x01}, 1, 0},
    {0x6A, (uint8_t[]){0x00}, 1, 0},
    {0x6B, (uint8_t[]){0x02}, 1, 0},
    {0x6C, (uint8_t[]){0x15}, 1, 0},
    {0x6D, (uint8_t[]){0x14}, 1, 0},
    {0x6E, (uint8_t[]){0x02}, 1, 0},
    {0x6F, (uint8_t[]){0x02}, 1, 0},
    {0x70, (uint8_t[]){0x02}, 1, 0},
    {0x71, (uint8_t[]){0x02}, 1, 0},
    {0x72, (uint8_t[]){0x02}, 1, 0},
    {0x73, (uint8_t[]){0x02}, 1, 0},
    {0x74, (uint8_t[]){0x02}, 1, 0},
    {0x75, (uint8_t[]){0x0E}, 1, 0},
    {0x76, (uint8_t[]){0x0F}, 1, 0},
    {0x77, (uint8_t[]){0x0C}, 1, 0},
    {0x78, (uint8_t[]){0x0D}, 1, 0},
    {0x79, (uint8_t[]){0x06}, 1, 0},
    {0x7A, (uint8_t[]){0x07}, 1, 0},
    {0x7B, (uint8_t[]){0x02}, 1, 0},
    {0x7C, (uint8_t[]){0x02}, 1, 0},
    {0x7D, (uint8_t[]){0x02}, 1, 0},
    {0x7E, (uint8_t[]){0x02}, 1, 0},
    {0x7F, (uint8_t[]){0x01}, 1, 0},
    {0x80, (uint8_t[]){0x00}, 1, 0},
    {0x81, (uint8_t[]){0x02}, 1, 0},
    {0x82, (uint8_t[]){0x14}, 1, 0},
    {0x83, (uint8_t[]){0x15}, 1, 0},
    {0x84, (uint8_t[]){0x02}, 1, 0},
    {0x85, (uint8_t[]){0x02}, 1, 0},
    {0x86, (uint8_t[]){0x02}, 1, 0},
    {0x87, (uint8_t[]){0x02}, 1, 0},
    {0x88, (uint8_t[]){0x02}, 1, 0},
    {0x89, (uint8_t[]){0x02}, 1, 0},
    {0x8A, (uint8_t[]){0x02}, 1, 0},

    {0xFF, (uint8_t[]){0x98, 0x81, 0x04}, 3, 0},
    {0x38, (uint8_t[]){0x01}, 1, 0},
    {0x39, (uint8_t[]){0x00}, 1, 0},
    {0x6C, (uint8_t[]){0x15}, 1, 0},
    {0x6E, (uint8_t[]){0x2A}, 1, 0},
    {0x6F, (uint8_t[]){0x33}, 1, 0},
    {0x3A, (uint8_t[]){0x94}, 1, 0},
    {0x8D, (uint8_t[]){0x14}, 1, 0},
    {0x87, (uint8_t[]){0xBA}, 1, 0},
    {0x26, (uint8_t[]){0x76}, 1, 0},
    {0xB2, (uint8_t[]){0xD1}, 1, 0},
    {0xB5, (uint8_t[]){0x06}, 1, 0},
    {0X3B, (uint8_t[]){0X98}, 1, 0},
    {0xFF, (uint8_t[]){0x98, 0x81, 0x01}, 3, 0},
    {0x22, (uint8_t[]){0x0A}, 1, 0},
    {0x31, (uint8_t[]){0x00}, 1, 0},
    {0x53, (uint8_t[]){0x71}, 1, 0},
    {0x55, (uint8_t[]){0x8F}, 1, 0},
    {0x40, (uint8_t[]){0x33}, 1, 0},
    {0x50, (uint8_t[]){0x96}, 1, 0},
    {0x51, (uint8_t[]){0x96}, 1, 0},
    {0x60, (uint8_t[]){0x23}, 1, 0},
    {0xA0, (uint8_t[]){0x08}, 1, 0},
    {0xA1, (uint8_t[]){0x1D}, 1, 0},
    {0xA2, (uint8_t[]){0x2A}, 1, 0},
    {0xA3, (uint8_t[]){0x10}, 1, 0},
    {0xA4, (uint8_t[]){0x15}, 1, 0},
    {0xA5, (uint8_t[]){0x28}, 1, 0},
    {0xA6, (uint8_t[]){0x1C}, 1, 0},
    {0xA7, (uint8_t[]){0x1D}, 1, 0},
    {0xA8, (uint8_t[]){0x7E}, 1, 0},
    {0xA9, (uint8_t[]){0x1D}, 1, 0},
    {0xAA, (uint8_t[]){0x29}, 1, 0},
    {0xAB, (uint8_t[]){0x6B}, 1, 0},
    {0xAC, (uint8_t[]){0x1A}, 1, 0},
    {0xAD, (uint8_t[]){0x18}, 1, 0},
    {0xAE, (uint8_t[]){0x4B}, 1, 0},
    {0xAF, (uint8_t[]){0x20}, 1, 0},
    {0xB0, (uint8_t[]){0x27}, 1, 0},
    {0xB1, (uint8_t[]){0x50}, 1, 0},
    {0xB2, (uint8_t[]){0x64}, 1, 0},
    {0xB3, (uint8_t[]){0x39}, 1, 0},
    {0xC0, (uint8_t[]){0x08}, 1, 0},
    {0xC1, (uint8_t[]){0x1D}, 1, 0},
    {0xC2, (uint8_t[]){0x2A}, 1, 0},
    {0xC3, (uint8_t[]){0x10}, 1, 0},
    {0xC4, (uint8_t[]){0x15}, 1, 0},
    {0xC5, (uint8_t[]){0x28}, 1, 0},
    {0xC6, (uint8_t[]){0x1C}, 1, 0},
    {0xC7, (uint8_t[]){0x1D}, 1, 0},
    {0xC8, (uint8_t[]){0x7E}, 1, 0},
    {0xC9, (uint8_t[]){0x1D}, 1, 0},
    {0xCA, (uint8_t[]){0x29}, 1, 0},
    {0xCB, (uint8_t[]){0x6B}, 1, 0},
    {0xCC, (uint8_t[]){0x1A}, 1, 0},
    {0xCD, (uint8_t[]){0x18}, 1, 0},
    {0xCE, (uint8_t[]){0x4B}, 1, 0},
    {0xCF, (uint8_t[]){0x20}, 1, 0},
    {0xD0, (uint8_t[]){0x27}, 1, 0},
    {0xD1, (uint8_t[]){0x50}, 1, 0},
    {0xD2, (uint8_t[]){0x64}, 1, 0},
    {0xD3, (uint8_t[]){0x39}, 1, 0},

    {0xFF, (uint8_t[]){0x98, 0x81, 0x00}, 3, 0},
    {0x3A, (uint8_t[]){0x77}, 1, 0},
    {0x36, (uint8_t[]){0x00}, 1, 0},
    {0x35, (uint8_t[]){0x00}, 1, 0},
    {0x35, (uint8_t[]){0x00}, 1, 0},
    {0x11, (uint8_t[]){0x00}, 0, 150},

    {0x29, (uint8_t[]){0x00}, 0, 20},
};

static const uint8_t i2c_init_seq_default[][2] = {
    {0x95, 0x11},
    {0x95, 0x17},
    {0x96, 0x00},
    {0x96, 0xFF}};

const DisplayConfig SCREEN_DEFAULT = {
    .name = "7-DSI-TOUCH-A",
    .hsync_pulse_width = 50,
    .hsync_back_porch = 239,
    .hsync_front_porch = 33,
    .vsync_pulse_width = 30,
    .vsync_back_porch = 20,
    .vsync_front_porch = 2,
    .prefer_speed = 80000000,
    .lane_bit_rate = 1000,
    .width = 720,
    .height = 1280,
    .rotation = 0,
    .auto_flush = true,
    .rst_pin = -1,
    .init_cmds = vendor_specific_init_default,
    .init_cmds_size = sizeof(vendor_specific_init_default) / sizeof(lcd_init_cmd_t),
    .i2c_address = 0x45,
    .i2c_sda_pin = 7,
    .i2c_scl_pin = 8,
    .i2c_clock_speed = 100000,
    .i2c_init_seq = i2c_init_seq_default,
    .i2c_init_seq_size = sizeof(i2c_init_seq_default) / (2 * sizeof(uint8_t))};

#elif CURRENT_SCREEN == SCREEN_2_8_DSI_TOUCH_A
//JD9852
static const lcd_init_cmd_t vendor_specific_init_default[] = {
     {0xDF, (uint8_t[]){0x98, 0x51, 0xE9}, 3, 0},

    // ---------------- PAGE0 0xDE 0x00 ----------------
    {0xDE, (uint8_t[]){0x00}, 1, 0},

    // VGMP,VGSP,VGMN,VGSN 4.5  0xB7 5字节
    {0xB7, (uint8_t[]){0x13, 0x7E, 0x13, 0x42}, 4, 0},

    // Set_R_GAMMA 0xC8 33个参数
    {0xC8, (uint8_t[]){
        0x3F,0x33,0x2D,0x1E,0x1A,0x1A,0x17,0x19,0x1C,0x1D,0x1E,0x1C,0x1C,0x1D,0x1D,0x0E,
        0x3F,0x33,0x2D,0x1E,0x1A,0x1A,0x18,0x19,0x1B,0x1D,0x1E,0x1B,0x1B,0x1D,0x1C,0x0E
    }, 32, 0},

    // POW_CTRL 0xB9 3字节
    {0xB9, (uint8_t[]){0x33, 0x08, 0xCC}, 3, 0},

    // DCDC_SEL 0xBB 9字节
    {0xBB, (uint8_t[]){0x46, 0x7A, 0xC0, 0x40, 0x7C, 0x60, 0x70, 0x70}, 8, 0},

    // VDDD_CTRL 0xBC 3字节
    {0xBC, (uint8_t[]){0x38, 0x3C}, 2, 0},

    // SETSTBA 0xC0 2字节
    {0xC0, (uint8_t[]){0x21, 0x20}, 2, 0},

    // SETPANEL(default) 0xC1 带1ms延时
    {0xC1, (uint8_t[]){0x16}, 1, 1},

    // SETRGBCYC 0xC3 10字节
    {0xC3, (uint8_t[]){0x08,0x00,0x0A,0x10,0x08,0x54,0x45,0x71,0x2C}, 9, 0},

    // SETRGBCYC(default) 0xC4 18字节
    {0xC4, (uint8_t[]){
        0x00,0xA0,0x79,0x0E,0x0A,0x16,0x79,0x0E,0x0A,0x16,
        0x79,0x0E,0x0A,0x16,0x82,0x00,0x03
    }, 17, 0},

    // SET_GD(default) 0xD0 7字节
    {0xD0, (uint8_t[]){0x04,0x0C,0x6A,0x0F,0x00,0x03}, 6, 0},

    // RAMCTRL(default) 0xD7 3字节
    {0xD7, (uint8_t[]){0x13, 0x00}, 2, 0},

    // ---------------- PAGE2 0xDE 0x02 延时1ms ----------------
    {0xDE, (uint8_t[]){0x02}, 1, 1},

    // DCDC_SET 0xB8 6字节
    {0xB8, (uint8_t[]){0x1F,0x8F,0x2F,0x2C,0x2B}, 5, 0},

    // 0xB2 5字节 延时1ms
    {0xB2, (uint8_t[]){0x30,0xFA,0x93,0x6E}, 4, 1},

    // 0xC1 5字节
    {0xC1, (uint8_t[]){0x10,0x66,0x66,0x01}, 4, 0},

    // 0xC4 3字节
    {0xC4, (uint8_t[]){0x7C, 0x03}, 2, 0},

    // 重复PAGE2 0xDE 0x02 延时1ms
    {0xDE, (uint8_t[]){0x02}, 1, 1},

    // OSCM 0xC5 4字节 延时1ms
    {0xC5, (uint8_t[]){0x4E, 0x00, 0x00}, 3, 1},

    // SETMIPI_2 0xCA 4字节 延时1ms
    {0xCA, (uint8_t[]){0x30, 0x20, 0xF4}, 3, 1},

    // ---------------- PAGE4 0xDE 0x04 延时1ms ----------------
    {0xDE, (uint8_t[]){0x04}, 1, 1},

    // SETPHY3 0xD3 2字节 延时1ms
    {0xD3, (uint8_t[]){0x3C}, 1, 1},

    // 切回PAGE0 0xDE 0x00 延时1ms
    {0xDE, (uint8_t[]){0x00}, 1, 1},


  //  {0x11, (uint8_t[]){0x00}, 0, 120},

 //   {0x29, (uint8_t[]){0x00}, 0, 0},

    { 0x11, (uint8_t[]){0x00},0, 120}, // Sleep out, delay 120ms
    // enable Command2
  {0x29, (uint8_t[]){0x00},0, 0} // Display on, delay 20ms
};

static const uint8_t i2c_init_seq_default[][2] = {
    {0x95, 0x11},
    {0x95, 0x17},
    {0x96, 0x00},
    {0x96, 0xFF}};

const DisplayConfig SCREEN_DEFAULT = {
    .name = "7-DSI-TOUCH-A",
    .hsync_pulse_width = 50,
    .hsync_back_porch = 239,
    .hsync_front_porch = 33,
    .vsync_pulse_width = 30,
    .vsync_back_porch = 20,
    .vsync_front_porch = 2,
    .prefer_speed = 20000000,
    .lane_bit_rate = 1000,   // 240x320@20MHz 只需约 320 Mbps；1400 实测白屏，1000 为安全预设（仍可由构造函数参数覆盖）
    .width = 240,
    .height = 320,
    .rotation = 0,
    .auto_flush = true,
    .rst_pin = -1,
    .init_cmds = vendor_specific_init_default,
    .init_cmds_size = sizeof(vendor_specific_init_default) / sizeof(lcd_init_cmd_t),
    .i2c_address = 0x45,
    .i2c_sda_pin = -1,
    .i2c_scl_pin = -1,
    .i2c_clock_speed = 100000,
    .i2c_init_seq = i2c_init_seq_default,
    .i2c_init_seq_size = sizeof(i2c_init_seq_default) / (2 * sizeof(uint8_t))};    
#else
#error "A valid screen size is not defined, please set the CURRENT_SCREEN macro"
#endif

int set_display_backlight(DEV_I2C_Port port, uint8_t brightness);
bool display_init(DEV_I2C_Port port);

inline const DisplayConfig& display_cfg = SCREEN_DEFAULT;
#endif
