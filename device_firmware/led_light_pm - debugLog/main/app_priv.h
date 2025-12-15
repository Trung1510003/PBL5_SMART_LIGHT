/*
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "esp_rmaker_core.h" 

#define DEFAULT_POWER       true
#define DEFAULT_HUE         180
#define DEFAULT_SATURATION  100
#define DEFAULT_BRIGHTNESS  5

/* ==== Default values for Android Effect ==== */
#define DEFAULT_ANDROID_FX_ENABLE        false
#define DEFAULT_ANDROID_FX_SPEED         125
#define DEFAULT_ANDROID_FX_WIDTH         125
#define DEFAULT_ANDROID_FX_COLOR_FX_HUE  120   // Xanh lá
#define DEFAULT_ANDROID_FX_COLOR_BG_HUE  0     // Đỏ

// ===== Aurora Fx defaults =====
#define DEFAULT_AURORA_FX_ENABLE          false
#define DEFAULT_AURORA_FX_SPEED           128     // 0–255
#define DEFAULT_AURORA_FX_INTENSITY       128     // 0–255

// 3 màu Aurora (Hue 0–360)
#define DEFAULT_AURORA_FX_COLOR1_HUE      140     // xanh lục ngả cyan
#define DEFAULT_AURORA_FX_COLOR2_HUE      200     // xanh dương
#define DEFAULT_AURORA_FX_COLOR3_HUE      280     // tím

// ===== DJ Fx defaults =====
#define DEFAULT_DJ_FX_ENABLE   false
#define DEFAULT_DJ_FX_SPEED    128     // 0–255

// ===== Chunchun Fx defaults =====
#define DEFAULT_CHUNCHUN_FX_ENABLE         false
#define DEFAULT_CHUNCHUN_FX_SPEED          128     // 0–255
#define DEFAULT_CHUNCHUN_FX_GAP            4       // 1–16
#define DEFAULT_CHUNCHUN_FX_COLOR_FX_HUE   120     // xanh lá
#define DEFAULT_CHUNCHUN_FX_COLOR_BG_HUE   0       // đỏ

// ===== Fire2012 Fx defaults =====
#define DEFAULT_FIRE_FX_ENABLE      false
#define DEFAULT_FIRE_FX_SPEED       128     // 0–255
#define DEFAULT_FIRE_FX_INTENSITY   128     // 0–255

// ===== Juggle Fx defaults =====
#define DEFAULT_JUGGLE_FX_ENABLE      false
#define DEFAULT_JUGGLE_FX_SPEED       128     // 0–255

// ===== Fireworks Fx defaults =====
#define DEFAULT_FIREWORKS_FX_ENABLE      false
#define DEFAULT_FIREWORKS_FX_SPEED       128     // 0–255
#define DEFAULT_FIREWORKS_FX_INTENSITY   128     // 0–255

// ===== Heartbeat Fx defaults =====
#define DEFAULT_HEARTBEAT_FX_ENABLE      false
#define DEFAULT_HEARTBEAT_FX_SPEED       128     // 0–255
#define DEFAULT_HEARTBEAT_FX_INTENSITY   128     // 0–255
#define DEFAULT_HEARTBEAT_FX_COLOR_FX_HUE  0     // đỏ – màu nhịp tim
#define DEFAULT_HEARTBEAT_FX_COLOR_BG_HUE  330   // tím đậm làm nền

// ===== Theater Fx defaults =====
#define DEFAULT_THEATER_FX_ENABLE      false
#define DEFAULT_THEATER_FX_SPEED       128     // 0–255
#define DEFAULT_THEATER_FX_GAP         128      // 0–255 (0: chi chít, 255: rất thưa)

extern esp_rmaker_device_t *light_device;

void app_driver_init(void);
esp_err_t app_light_set(uint32_t hue, uint32_t saturation, uint32_t brightness);
esp_err_t app_light_set_power(bool power);
esp_err_t app_light_set_brightness(uint16_t brightness);
esp_err_t app_light_set_hue(uint16_t hue);
esp_err_t app_light_set_saturation(uint16_t saturation);

esp_err_t app_light_set_android_fx(bool enable,
                                   int speed,
                                   int width,
                                   int color_fx_hue,
                                   int color_bg_hue);

esp_err_t app_light_set_aurora_fx(bool enable,
                                  int speed,
                                  int intensity,
                                  int color1_hue,
                                  int color2_hue,
                                  int color3_hue);

esp_err_t app_light_set_dj_fx(bool enable,
                              int speed);

esp_err_t app_light_set_chunchun_fx(bool enable,
                                    int speed,
                                    int gap_size,
                                    int color_fx_hue,
                                    int color_bg_hue);

esp_err_t app_light_set_fire_fx(bool enable,
                                int speed,
                                int intensity);

esp_err_t app_light_set_juggle_fx(bool enable,
                                  int speed);

esp_err_t app_light_set_fireworks_fx(bool enable,
                                     int speed,
                                     int intensity);

esp_err_t app_light_set_heartbeat_fx(bool enable,
                                     int speed,
                                     int intensity,
                                     int color_fx_hue,
                                     int color_bg_hue);

esp_err_t app_light_set_theater_fx(bool enable,
                                   int speed,
                                   int gap_size);

esp_err_t app_pm_init(void);
esp_err_t app_pm_lock_acquire(void);
esp_err_t app_pm_lock_release(void);
