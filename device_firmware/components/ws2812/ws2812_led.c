/*  WS2812 RGB LED helper functions
 *
 *  Public Domain (or CC0)
 */

#include <stdint.h>
#include <esp_err.h>
#include <esp_log.h>

static const char *TAG = "ws2812_led";

#ifdef CONFIG_WS2812_LED_ENABLE
#include <driver/rmt.h>
#include "led_strip.h"

#define RMT_TX_CHANNEL      RMT_CHANNEL_0
#define WS2812_LED_COUNT    64          // ✅ Số lượng LED trong dải
#define WS2812_LED_GPIO     CONFIG_WS2812_LED_GPIO

static led_strip_t *g_strip;

/**
 * @brief Chuyển đổi HSV -> RGB
 */
static void ws2812_led_hsv2rgb(uint32_t h, uint32_t s, uint32_t v,
                               uint32_t *r, uint32_t *g, uint32_t *b)
{
    h %= 360;
    uint32_t rgb_max = v * 2.55f;
    uint32_t rgb_min = rgb_max * (100 - s) / 100.0f;
    uint32_t i = h / 60;
    uint32_t diff = h % 60;
    uint32_t rgb_adj = (rgb_max - rgb_min) * diff / 60;

    switch (i) {
    case 0:
        *r = rgb_max;
        *g = rgb_min + rgb_adj;
        *b = rgb_min;
        break;
    case 1:
        *r = rgb_max - rgb_adj;
        *g = rgb_max;
        *b = rgb_min;
        break;
    case 2:
        *r = rgb_min;
        *g = rgb_max;
        *b = rgb_min + rgb_adj;
        break;
    case 3:
        *r = rgb_min;
        *g = rgb_max - rgb_adj;
        *b = rgb_max;
        break;
    case 4:
        *r = rgb_min + rgb_adj;
        *g = rgb_min;
        *b = rgb_max;
        break;
    default:
        *r = rgb_max;
        *g = rgb_min;
        *b = rgb_max - rgb_adj;
        break;
    }
}

/**
 * @brief Set màu RGB cho toàn bộ dải WS2812
 */
esp_err_t ws2812_led_set_rgb(uint32_t red, uint32_t green, uint32_t blue)
{
    if (!g_strip) {
        return ESP_ERR_INVALID_STATE;
    }

    for (uint32_t i = 0; i < WS2812_LED_COUNT; i++) {
        g_strip->set_pixel(g_strip, i, red, green, blue);
    }

    g_strip->refresh(g_strip, 100);
    return ESP_OK;
}

/**
 * @brief Set màu HSV cho toàn bộ dải WS2812
 */
esp_err_t ws2812_led_set_hsv(uint32_t hue, uint32_t saturation, uint32_t value)
{
    if (!g_strip) {
        return ESP_ERR_INVALID_STATE;
    }
    uint32_t red = 0, green = 0, blue = 0;
    ws2812_led_hsv2rgb(hue, saturation, value, &red, &green, &blue);
    return ws2812_led_set_rgb(red, green, blue);
}

// ====== HELPER CHO HIỆU ỨNG ANDROID ======

esp_err_t ws2812_led_set_pixel(uint32_t index, uint32_t red, uint32_t green, uint32_t blue)
{
    if (!g_strip) {
        return ESP_ERR_INVALID_STATE;
    }
    if (index >= WS2812_LED_COUNT) {
        return ESP_ERR_INVALID_ARG;
    }
    return g_strip->set_pixel(g_strip, index, red, green, blue);
}

esp_err_t ws2812_led_refresh(void)
{
    if (!g_strip) {
        return ESP_ERR_INVALID_STATE;
    }
    return g_strip->refresh(g_strip, 100);
}

uint32_t ws2812_led_get_count(void)
{
    return WS2812_LED_COUNT;   // 64 LED theo define sẵn
}


/**
 * @brief Xóa (tắt) toàn bộ LED
 */
esp_err_t ws2812_led_clear(void)
{
    if (!g_strip) {
        return ESP_ERR_INVALID_STATE;
    }
    g_strip->clear(g_strip, 100);
    return ESP_OK;
}

#include "driver/gpio.h"
#include "driver/rmt.h"   // file bạn đã include rmt.h rồi

esp_err_t ws2812_led_data_hold_low(bool enable)
{
    if (enable) {
        // Clear 1 lần để tắt LED
        if (g_strip) {
            g_strip->clear(g_strip, 100);
        }

        // Chiếm GPIO và giữ LOW + pulldown
        gpio_set_direction(WS2812_LED_GPIO, GPIO_MODE_OUTPUT);
        gpio_set_level(WS2812_LED_GPIO, 0);
        gpio_pulldown_en(WS2812_LED_GPIO);
        gpio_pullup_dis(WS2812_LED_GPIO);

        return ESP_OK;
    } else {
        // Nhả pulldown
        gpio_pulldown_dis(WS2812_LED_GPIO);
        gpio_pullup_dis(WS2812_LED_GPIO);

        // ✅ Quan trọng: gắn lại chân GPIO cho RMT TX channel
        esp_err_t err = rmt_set_gpio(RMT_TX_CHANNEL, RMT_MODE_TX, WS2812_LED_GPIO, false);
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "rmt_set_gpio failed: %d", (int)err);
            return err;
        }
        return ESP_OK;
    }
}


/**
 * @brief Khởi tạo WS2812 (qua RMT)
 */
esp_err_t ws2812_led_init(void)
{
    rmt_config_t config = RMT_DEFAULT_CONFIG_TX(WS2812_LED_GPIO, RMT_TX_CHANNEL);
    config.clk_div = 2;  // 40MHz

    if (rmt_config(&config) != ESP_OK) {
        ESP_LOGE(TAG, "RMT Config failed.");
        return ESP_FAIL;
    }
    if (rmt_driver_install(config.channel, 0, 0) != ESP_OK) {
        ESP_LOGE(TAG, "RMT Driver install failed.");
        return ESP_FAIL;
    }

    // Cấu hình LED strip
    led_strip_config_t strip_config = LED_STRIP_DEFAULT_CONFIG(WS2812_LED_COUNT,
                                                               (led_strip_dev_t)config.channel);
    g_strip = led_strip_new_rmt_ws2812(&strip_config);
    if (!g_strip) {
        ESP_LOGE(TAG, "Install WS2812 driver failed.");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "WS2812 initialized with %d LEDs.", WS2812_LED_COUNT);
    return ESP_OK;
}

#else /* !CONFIG_WS2812_LED_ENABLE */

esp_err_t ws2812_led_set_rgb(uint32_t red, uint32_t green, uint32_t blue) { return ESP_OK; }
esp_err_t ws2812_led_set_hsv(uint32_t hue, uint32_t saturation, uint32_t value) { return ESP_OK; }
esp_err_t ws2812_led_clear(void) { return ESP_OK; }
esp_err_t ws2812_led_init(void)
{
    ESP_LOGW(TAG, "WS2812 LED is disabled");
    return ESP_OK;
}
esp_err_t ws2812_led_data_hold_low(bool enable) { (void)enable; return ESP_OK; }

#endif /* CONFIG_WS2812_LED_ENABLE */
