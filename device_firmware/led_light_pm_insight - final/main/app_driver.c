#include <stdio.h>
#include "esp_log.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "iot_button.h"
#include <esp_rmaker_utils.h>

#include DEVELOPMENT_BOARD
#include "app_priv.h"

/* WS2812B library */
#include <ws2812_led.h>

#define TAG "app_driver"
#define REBOOT_DELAY  2

/* ===== PROTOTYPES (FIX LỖI IMPLICIT DECLARATION) ===== */
int  app_driver_set_state(bool state);
bool app_driver_get_state(void);

/* ===== Global states ===== */
static bool g_output_state = true;

static uint16_t g_hue        = DEFAULT_HUE;
static uint16_t g_saturation = DEFAULT_SATURATION;
static uint16_t g_value      = DEFAULT_BRIGHTNESS;
static bool     g_power      = DEFAULT_POWER;

/* ===== WS2812B helpers ===== */

static esp_err_t app_light_set_led(uint32_t hue,
                                   uint32_t saturation,
                                   uint32_t brightness)
{
    if (!g_power) {
        g_power = true;
    }
    return ws2812_led_set_hsv(hue, saturation, brightness);
}

static esp_err_t app_light_init(void)
{
    esp_err_t err = ws2812_led_init();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "ws2812_led_init failed");
        return err;
    }

    if (g_power) {
        ws2812_led_set_hsv(g_hue, g_saturation, g_value);
    } else {
        ws2812_led_clear();
    }
    return ESP_OK;
}

/* ===== Button callbacks ===== */

static void push_btn_cb(void *arg)
{
    app_driver_set_state(!g_output_state);
}

static void factory_reset_trigger(void *arg)
{
    esp_rmaker_factory_reset(0, REBOOT_DELAY);
}

/* ===== Driver init ===== */

void app_driver_init(void)
{
    ESP_ERROR_CHECK(app_light_init());

    button_config_t btn_cfg = {
        .type = BUTTON_TYPE_GPIO,
        .gpio_button_config = {
            .gpio_num     = LIGHT_BUTTON_GPIO,
            .active_level = LIGHT_BUTTON_ACTIVE_LEVEL,
        },
    };

    button_handle_t btn_handle = iot_button_create(&btn_cfg);
    if (btn_handle) {
        iot_button_register_cb(btn_handle,
                               BUTTON_SINGLE_CLICK,
                               push_btn_cb);

        iot_button_register_cb(btn_handle,
                               BUTTON_LONG_PRESS_START,
                               factory_reset_trigger);
    }

    app_light_set_power(true);
}

/* ===== Public APIs ===== */

int IRAM_ATTR app_driver_set_state(bool state)
{
    if (g_output_state != state) {
        g_output_state = state;

        if (state) {
            ESP_LOGI(TAG, "Light ON");
            app_light_set_power(true);
        } else {
            ESP_LOGI(TAG, "Light OFF");
            app_light_set_power(false);
        }
    }
    return ESP_OK;
}

bool app_driver_get_state(void)
{
    return g_output_state;
}

esp_err_t app_light_set_power(bool power)
{
    g_power = power;

    if (power) {
        return ws2812_led_set_hsv(g_hue, g_saturation, g_value);
    } else {
        ws2812_led_clear();
        return ESP_OK;
    }
}

esp_err_t app_light_set(uint32_t hue,
                        uint32_t saturation,
                        uint32_t brightness)
{
    g_hue        = hue;
    g_saturation = saturation;
    g_value      = brightness;
    return app_light_set_led(hue, saturation, brightness);
}

esp_err_t app_light_set_brightness(uint16_t brightness)
{
    g_value = brightness;
    return app_light_set_led(g_hue, g_saturation, g_value);
}

esp_err_t app_light_set_hue(uint16_t hue)
{
    g_hue = hue;
    return app_light_set_led(g_hue, g_saturation, g_value);
}

esp_err_t app_light_set_saturation(uint16_t saturation)
{
    g_saturation = saturation;
    return app_light_set_led(g_hue, g_saturation, g_value);
}
