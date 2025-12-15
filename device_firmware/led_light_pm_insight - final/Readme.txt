Dưới đây là **README hoàn chỉnh**, bạn có thể **copy thẳng bỏ vào repo** (`README.md`) cho team dùng lại.
Mình trình bày theo kiểu **setup → code → debug → checklist**, đúng những gì bạn vừa làm xong.

---

# ESP RainMaker + ESP Insights

## Custom Power Metrics (Sleep / APB_MAX) – Setup Guide

Tài liệu này mô tả **cấu hình tối thiểu & chuẩn** để chạy:

* ESP RainMaker
* ESP Insights
* Custom metrics: **Light Power**, **Sleep Time %**, **APB_MAX Time %**

Áp dụng cho ESP32 / ESP32-C3 / ESP32-S3.

---

## 1. Yêu cầu môi trường

* **ESP-IDF**: ≥ v4.4 (khuyến nghị v5.x)
* Device đã **claim** trên RainMaker
* Kết nối Internet (Wi-Fi)

---

## 2. Cấu hình `menuconfig` (BẮT BUỘC)

Chạy:

```bash
idf.py menuconfig
```

### 2.1 ESP Insights

```
Component config →
  ESP Insights →
    [✓] Enable ESP Insights
    [✓] Transport → MQTT
    [✓] Enable heap metrics
    [✓] Enable Wi-Fi metrics
    (✓) Enable command response        (khuyến nghị)
```

⚠️ **Bắt buộc**: `Transport = MQTT`
Nếu không → log có `[METRIC]` nhưng **dashboard không có dữ liệu**.

---

### 2.2 Power Management

```
Component config →
  Power Management →
    [✓] Support for power management
    [✓] Enable tickless idle           (khuyến nghị)
```

Nếu không bật:

* `esp_pm_dump_locks()` **không có Mode stats**
* Metric Sleep / APB_MAX không tồn tại

---

### 2.3 FreeRTOS (khuyến nghị)

```
Component config →
  FreeRTOS →
    [✓] Tickless idle support
```

---

## 3. Cấu hình RainMaker (BẮT BUỘC)

### 3.1 Enable time sync

```c
esp_rmaker_config_t cfg = {
    .enable_time_sync = true,
};
```

⚠️ Phải thấy log:

```
SNTP Synchronised.
The current time is: 2025 ...
```

Không sync time → **Insights dashboard trống hoặc lệch timeline**.

---

## 4. Custom Metrics – Thiết kế chuẩn

### 4.1 Danh sách metric

| Metric key               | Ý nghĩa             | Giá trị |
| ------------------------ | ------------------- | ------- |
| `light/light_power`      | Trạng thái đèn      | 0 / 1   |
| `pm/pm_sleep_time_pct`   | % thời gian sleep   | 0 – 100 |
| `pm/pm_apb_max_time_pct` | % thời gian APB_MAX | 0 – 100 |

---

### 4.2 Register metric (QUAN TRỌNG)

```c
esp_diag_metrics_register("light", "light_power",
                          "Light Power", "unit", ESP_DIAG_DATA_TYPE_UINT);

esp_diag_metrics_register("pm", "pm_sleep_time_pct",
                          "Sleep Time %", "%", ESP_DIAG_DATA_TYPE_UINT);

esp_diag_metrics_register("pm", "pm_apb_max_time_pct",
                          "APB_MAX Time %", "%", ESP_DIAG_DATA_TYPE_UINT);
```

⚠️ **Unit phải là `"%"`**
Không dùng `"power"` → dashboard sẽ scale sai (0..1).

---

### 4.3 Report metric (đúng đơn vị)

```c
metric_report_uint("pm", "pm_sleep_time_pct", sleep_pct);   // 0..100
metric_report_uint("pm", "pm_apb_max_time_pct", apbmax_pct);
```

❌ **Không nhân `*100`**

---

## 5. Chu kỳ gửi dữ liệu

* **Sample interval** (firmware): `30s`
* **Upload interval** (ESP Insights): ~`60s`

Điều này là bình thường:

* 30s → `esp_diag_metrics_add_*()`
* 60s → batch gửi lên cloud

---

## 6. Parse Power Management (ESP-IDF chuẩn)

Metric power được lấy từ:

```c
esp_pm_dump_locks(stdout);
```

### Lưu ý quan trọng

* `SLEEP` **có thể không tồn tại**
* Nếu device **không vào light sleep** → `SLEEP` = 0 (không phải lỗi)

Parse phải:

* duyệt từng dòng
* trim space
* lấy **token cuối cùng**
* bỏ `%` nếu có

---

## 7. Dashboard ESP Insights – Cách xem đúng

1. Chọn **đúng Node**
2. Time range: **Last 1 hour** hoặc **24 hours**
3. Bấm **Reload**
4. Trong chart:

   * Filters → bật series
   * Tắt **Reboots / Crashes** nếu che đồ thị

---

## 8. Hiểu đúng dữ liệu (không nhầm là lỗi)

| Hiện tượng        | Ý nghĩa                                         |
| ----------------- | ----------------------------------------------- |
| Sleep = 0%        | Device không sleep (Wi-Fi / RainMaker giữ lock) |
| APB_MAX cao       | CPU/Wi-Fi hoạt động nhiều                       |
| Có `[METRIC]` log | Firmware OK                                     |
| Không thấy đường  | Thường do unit / time / filter                  |

---

## 9. Checklist nhanh (copy dùng mỗi project)

* [ ] `CONFIG_ESP_INSIGHTS_TRANSPORT_MQTT=y`
* [ ] `app_insights_enable()`
* [ ] metric unit = `%`
* [ ] metric value = 0..100
* [ ] `enable_time_sync = true`
* [ ] Power Management enabled
* [ ] Dashboard reload + đúng time range

---

## 10. Gợi ý mở rộng

* Gộp `SLEEP + APB_MAX + CPU_MAX = 100%` (sanity check)
* Alert: `Sleep < 20% trong 5 phút`
* So sánh power profile giữa firmware versions
* Tối ưu PM để tăng Sleep Time %

---

**Status:** ✅ Verified & working với ESP RainMaker + ESP Insights
**Last updated:** 2025

---
