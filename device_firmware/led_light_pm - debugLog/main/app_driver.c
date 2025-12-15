/*
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#include "esp_log.h"
#include "esp_err.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "iot_button.h"
#include <esp_rmaker_utils.h>

#include DEVELOPMENT_BOARD
#include "app_priv.h"
#include "ws2812_led.h"

#define TAG "app_driver"

#define REBOOT_DELAY        2

/* ======= Internal State ======= */
/* RainMaker "Light" state */
static bool     g_power      = DEFAULT_POWER;
static uint16_t g_hue        = DEFAULT_HUE;         // 0..360
static uint16_t g_saturation = DEFAULT_SATURATION;  // 0..100
static uint16_t g_brightness = DEFAULT_BRIGHTNESS;  // 0..100 (intensity/value)

/* Effect flags (placeholder for future implementation) */
static bool g_android_fx_enable    = DEFAULT_ANDROID_FX_ENABLE;
static bool g_aurora_fx_enable     = DEFAULT_AURORA_FX_ENABLE;
static bool g_dj_fx_enable         = DEFAULT_DJ_FX_ENABLE;
static bool g_chunchun_fx_enable   = DEFAULT_CHUNCHUN_FX_ENABLE;
static bool g_fire_fx_enable       = DEFAULT_FIRE_FX_ENABLE;
static bool g_juggle_fx_enable     = DEFAULT_JUGGLE_FX_ENABLE;
static bool g_fireworks_fx_enable  = DEFAULT_FIREWORKS_FX_ENABLE;
static bool g_heartbeat_fx_enable  = DEFAULT_HEARTBEAT_FX_ENABLE;
static bool g_theater_fx_enable    = DEFAULT_THEATER_FX_ENABLE;

/* Forward declarations */
static esp_err_t app_ws2812_apply_current_color(void);
static void app_effects_disable_all(void);
static bool app_any_fx_enabled(void);

/* ======= Button callbacks ======= */
static void push_btn_cb(void *arg)
{
    (void)arg;
    app_light_set_power(!g_power);
}

static void factory_reset_trigger(void *arg)
{
    (void)arg;
    esp_rmaker_factory_reset(0, REBOOT_DELAY);
}

/* ======= Init ======= */
void app_driver_init(void)
{
    /* Configure push button */
    button_config_t btn_cfg = {
        .type = BUTTON_TYPE_GPIO,
        .gpio_button_config = {
            .gpio_num     = LIGHT_BUTTON_GPIO,
            .active_level = LIGHT_BUTTON_ACTIVE_LEVEL,
        },
    };
    button_handle_t btn_handle = iot_button_create(&btn_cfg);
    if (btn_handle) {
        iot_button_register_cb(btn_handle, BUTTON_SINGLE_CLICK, push_btn_cb);
        iot_button_register_cb(btn_handle, BUTTON_LONG_PRESS_START, factory_reset_trigger);
    }

    /* WS2812 init */
    ESP_ERROR_CHECK(ws2812_led_init());

    /* Apply default state */
    ESP_ERROR_CHECK(app_light_set_power(g_power));
    if (g_power) {
        ESP_ERROR_CHECK(app_ws2812_apply_current_color());
    } else {
        ESP_ERROR_CHECK(ws2812_led_clear());
    }
}

/* Keep this function because your old driver used it (button toggling) :contentReference[oaicite:6]{index=6} */
int IRAM_ATTR app_driver_set_state(bool state)
{
    /* Map to power */
    return (int)app_light_set_power(state);
}

bool app_driver_get_state(void)
{
    return g_power;
}

/* ======= Core Light APIs (used by RainMaker write_cb) ======= */
esp_err_t app_light_set_power(bool power)
{
    if (g_power == power) {
        return ESP_OK;
    }
    g_power = power;

    if (g_power) {
        /* PM Lock (code2 style) */
        app_pm_lock_acquire();

        ESP_LOGI(TAG, "Light ON (WS2812)");
        /* If any effect is enabled, future code may start effect task here.
           For now, we just show the base color. */
        if (!app_any_fx_enabled()) {
            return app_ws2812_apply_current_color();
        } else {
            /* Placeholder: effects currently not running; show base color anyway */
            return app_ws2812_apply_current_color();
        }
    } else {
        ESP_LOGI(TAG, "Light OFF (WS2812)");
        esp_err_t err = ws2812_led_clear();

        /* PM UnLock */
        app_pm_lock_release();
        return err;
    }
}

esp_err_t app_light_set(uint32_t hue, uint32_t saturation, uint32_t brightness)
{
    /* Update state */
    if (hue > 360) hue = 360;
    if (saturation > 100) saturation = 100;
    if (brightness > 100) brightness = 100;

    g_hue        = (uint16_t)hue;
    g_saturation = (uint16_t)saturation;
    g_brightness = (uint16_t)brightness;

    if (!g_power) {
        return ESP_OK;
    }

    /* If effects are enabled, in the future you may choose to ignore manual color updates.
       For now we still apply so UI feels responsive. */
    return app_ws2812_apply_current_color();
}

esp_err_t app_light_set_brightness(uint16_t brightness)
{
    if (brightness > 100) brightness = 100;
    g_brightness = brightness;

    if (!g_power) {
        return ESP_OK;
    }
    return app_ws2812_apply_current_color();
}

esp_err_t app_light_set_hue(uint16_t hue)
{
    if (hue > 360) hue = 360;
    g_hue = hue;

    if (!g_power) {
        return ESP_OK;
    }
    return app_ws2812_apply_current_color();
}

esp_err_t app_light_set_saturation(uint16_t saturation)
{
    if (saturation > 100) saturation = 100;
    g_saturation = saturation;

    if (!g_power) {
        return ESP_OK;
    }
    return app_ws2812_apply_current_color();
}

/* ======= Effect APIs (placeholders, ready for future app_priv.h usage) ======= */
static void app_effects_disable_all(void)
{
    g_android_fx_enable   = false;
    g_aurora_fx_enable    = false;
    g_dj_fx_enable        = false;
    g_chunchun_fx_enable  = false;
    g_fire_fx_enable      = false;
    g_juggle_fx_enable    = false;
    g_fireworks_fx_enable = false;
    g_heartbeat_fx_enable = false;
    g_theater_fx_enable   = false;
}

static bool app_any_fx_enabled(void)
{
    return g_android_fx_enable || g_aurora_fx_enable || g_dj_fx_enable ||
           g_chunchun_fx_enable || g_fire_fx_enable || g_juggle_fx_enable ||
           g_fireworks_fx_enable || g_heartbeat_fx_enable || g_theater_fx_enable;
}

/* Android Fx */
esp_err_t app_light_set_android_fx(bool enable, int speed, int width, int color_fx_hue, int color_bg_hue)
{
    (void)speed; (void)width; (void)color_fx_hue; (void)color_bg_hue;

    if (enable) {
        app_effects_disable_all();
        g_android_fx_enable = true;
        ESP_LOGI(TAG, "Android FX enabled (placeholder)");
    } else {
        g_android_fx_enable = false;
        ESP_LOGI(TAG, "Android FX disabled");
    }

    if (g_power) {
        return app_ws2812_apply_current_color();
    }
    return ESP_OK;
}

/* Aurora Fx */
esp_err_t app_light_set_aurora_fx(bool enable, int speed, int intensity,
                                  int color1_hue, int color2_hue, int color3_hue)
{
    (void)speed; (void)intensity; (void)color1_hue; (void)color2_hue; (void)color3_hue;

    if (enable) {
        app_effects_disable_all();
        g_aurora_fx_enable = true;
        ESP_LOGI(TAG, "Aurora FX enabled (placeholder)");
    } else {
        g_aurora_fx_enable = false;
        ESP_LOGI(TAG, "Aurora FX disabled");
    }

    if (g_power) {
        return app_ws2812_apply_current_color();
    }
    return ESP_OK;
}

/* DJ Fx */
esp_err_t app_light_set_dj_fx(bool enable, int speed)
{
    (void)speed;

    if (enable) {
        app_effects_disable_all();
        g_dj_fx_enable = true;
        ESP_LOGI(TAG, "DJ FX enabled (placeholder)");
    } else {
        g_dj_fx_enable = false;
        ESP_LOGI(TAG, "DJ FX disabled");
    }

    if (g_power) {
        return app_ws2812_apply_current_color();
    }
    return ESP_OK;
}

/* Chunchun Fx */
esp_err_t app_light_set_chunchun_fx(bool enable, int speed, int gap_size,
                                    int color_fx_hue, int color_bg_hue)
{
    (void)speed; (void)gap_size; (void)color_fx_hue; (void)color_bg_hue;

    if (enable) {
        app_effects_disable_all();
        g_chunchun_fx_enable = true;
        ESP_LOGI(TAG, "Chunchun FX enabled (placeholder)");
    } else {
        g_chunchun_fx_enable = false;
        ESP_LOGI(TAG, "Chunchun FX disabled");
    }

    if (g_power) {
        return app_ws2812_apply_current_color();
    }
    return ESP_OK;
}

/* Fire2012 Fx */
esp_err_t app_light_set_fire_fx(bool enable, int speed, int intensity)
{
    (void)speed; (void)intensity;

    if (enable) {
        app_effects_disable_all();
        g_fire_fx_enable = true;
        ESP_LOGI(TAG, "Fire FX enabled (placeholder)");
    } else {
        g_fire_fx_enable = false;
        ESP_LOGI(TAG, "Fire FX disabled");
    }

    if (g_power) {
        return app_ws2812_apply_current_color();
    }
    return ESP_OK;
}

/* Juggle Fx */
esp_err_t app_light_set_juggle_fx(bool enable, int speed)
{
    (void)speed;

    if (enable) {
        app_effects_disable_all();
        g_juggle_fx_enable = true;
        ESP_LOGI(TAG, "Juggle FX enabled (placeholder)");
    } else {
        g_juggle_fx_enable = false;
        ESP_LOGI(TAG, "Juggle FX disabled");
    }

    if (g_power) {
        return app_ws2812_apply_current_color();
    }
    return ESP_OK;
}

/* Fireworks Fx */
esp_err_t app_light_set_fireworks_fx(bool enable, int speed, int intensity)
{
    (void)speed; (void)intensity;

    if (enable) {
        app_effects_disable_all();
        g_fireworks_fx_enable = true;
        ESP_LOGI(TAG, "Fireworks FX enabled (placeholder)");
    } else {
        g_fireworks_fx_enable = false;
        ESP_LOGI(TAG, "Fireworks FX disabled");
    }

    if (g_power) {
        return app_ws2812_apply_current_color();
    }
    return ESP_OK;
}

/* Heartbeat Fx */
esp_err_t app_light_set_heartbeat_fx(bool enable, int speed, int intensity,
                                     int color_fx_hue, int color_bg_hue)
{
    (void)speed; (void)intensity; (void)color_fx_hue; (void)color_bg_hue;

    if (enable) {
        app_effects_disable_all();
        g_heartbeat_fx_enable = true;
        ESP_LOGI(TAG, "Heartbeat FX enabled (placeholder)");
    } else {
        g_heartbeat_fx_enable = false;
        ESP_LOGI(TAG, "Heartbeat FX disabled");
    }

    if (g_power) {
        return app_ws2812_apply_current_color();
    }
    return ESP_OK;
}

/* Theater Fx */
esp_err_t app_light_set_theater_fx(bool enable, int speed, int gap_size)
{
    (void)speed; (void)gap_size;

    if (enable) {
        app_effects_disable_all();
        g_theater_fx_enable = true;
        ESP_LOGI(TAG, "Theater FX enabled (placeholder)");
    } else {
        g_theater_fx_enable = false;
        ESP_LOGI(TAG, "Theater FX disabled");
    }

    if (g_power) {
        return app_ws2812_apply_current_color();
    }
    return ESP_OK;
}

/* ======= Internal helpers ======= */
static esp_err_t app_ws2812_apply_current_color(void)
{
    /* Safety: if brightness = 0 => clear */
    if (g_brightness == 0) {
        return ws2812_led_clear();
    }

    /* Use WS2812 HSV API (your ws2812_led.c converts HSV->RGB and applies to full strip) */
    return ws2812_led_set_hsv((uint32_t)g_hue, (uint32_t)g_saturation, (uint32_t)g_brightness);
}
