# Smart Light ESP32-C3 – Device Firmware

Repository/thư mục này chứa mã nguồn firmware cho dự án Smart Light chạy trên ESP32-C3, gồm các phiên bản từ điều khiển cơ bản đến tối ưu năng lượng và giám sát từ xa.

## Cấu trúc thư mục

### 1) `components/`
Chứa các **driver/thành phần cần thiết** dùng chung cho dự án (ví dụ: driver LED, button, tiện ích hệ thống, …).  
Thư mục này đóng vai trò nền tảng để các project phía dưới tái sử dụng.

### 2) `led_light/` (Firmware v1.0.0)
Phiên bản firmware **1.0.0**: triển khai chức năng điều khiển cơ bản thông qua ESP RainMaker:
- Bật/tắt đèn
- Điều chỉnh độ sáng
- Thay đổi màu sắc

### 3) `led_light_pm - debugLog/`
Phiên bản dùng để **debug và kiểm tra tối ưu năng lượng**:
- Cấu hình Power Management (DFS/Light-sleep)
- In log thống kê (ví dụ: `esp_pm_dump_locks`) để theo dõi trạng thái `SLEEP`, `APB_MAX`, …

### 4) `led_light_pm_insight - final/` (Firmware v2.0.0 – Final)
Phiên bản **final (2.0.0)** kết hợp đầy đủ chức năng:
- Bổ sung **9 device hiệu ứng ánh sáng** (tinh chỉnh tốc độ, màu sắc, pha trộn, …)
- **Tối ưu tiêu thụ năng lượng**: khi đèn tắt, hệ thống vào chế độ ngủ (sleep) để giảm điện năng
- Tích hợp **ESP Insights** để giám sát từ xa:
  - Wi-Fi
  - Heap
  - Custom metrics: trạng thái đèn (on/off), độ sáng, trạng thái thiết bị (sleep/active)

## Ghi chú
- Để OTA thành công, firmware mới cần **cùng tên project** với phiên bản trước và **version cao hơn**.
- Tệp firmware OTA là file `.bin` được tạo sau bước build.

=====================================================================================================
'esp-rainmaker-android': thư mục cá nhân hóa app IoT 