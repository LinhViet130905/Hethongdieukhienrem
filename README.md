\# 🏠 Hệ Thống Rèm Cửa Thông Minh (Smart Curtain IoT)



\[!\[ESP8266](https://img.shields.io/badge/ESP8266-NodeMCU-blue.svg)](https://www.espressif.com/)

\[!\[Blynk](https://img.shields.io/badge/Blynk-IoT-green.svg)](https://blynk.io/)

\[!\[C++](https://img.shields.io/badge/Language-C++-orange.svg)](https://isocpp.org/)



\*\*Đồ án:\*\* Thiết kế và triển khai hệ thống nhúng IoT sử dụng trong nhà thông minh

\*\*Đơn vị:\*\* Học viện Công nghệ Bưu chính Viễn thông cơ sở TP.HCM (PTITHCM)



\---



\## 👥 Nhóm thực hiện: Nhóm 8

\* \*\*Lý Việt Linh\*\* - MSSV: N23DCCI039 - Vai trò: Thiết kế phần cứng

\* \*\*Hồ Nguyễn Hoàng\*\* - MSSV: N23ĐCCI026 - Vai trò: Thiết kế phần mềm



\---



\## 📖 Mô tả đề tài

Dự án tập trung nghiên cứu, thiết kế và chế tạo mô hình rèm cửa thông minh hoạt động dựa trên nền tảng vi điều khiển SoC ESP8266. Hệ thống ứng dụng công nghệ Internet vạn vật (IoT) để mang lại trải nghiệm tự động hóa cho không gian sống, đồng thời loại bỏ các cơ cấu cảm biến hành trình vật lý rườm rà bằng thuật toán giám sát dòng điện thông minh.



\### ✨ Các tính năng chính (Key Features)

1\. \*\*Chế độ Thủ công (Manual Mode):\*\* Điều khiển Đóng/Mở/Dừng trực tiếp qua nút nhấn vật lý hoặc ứng dụng di động Blynk.

2\. \*\*Chế độ Ánh sáng (Auto-Light Mode):\*\* Tự động đóng rèm khi trời nắng gắt và mở rèm khi trời râm mát dựa trên cảm biến quang trở (LDR).

3\. \*\*Chế độ Lịch trình (Auto-Schedule Mode):\*\* Hoạt động chuẩn xác theo các khung giờ được cài đặt trước nhờ module thời gian thực RTC DS3231 (hoạt động kể cả khi mất mạng).

4\. \*\*Bảo vệ phần cứng thông minh:\*\* Thuật toán liên tục giám sát dòng tiêu thụ qua IC INA219. Tự động ngắt cơ cấu truyền động khi phát hiện kẹt rèm hoặc chạy hết hành trình, thay thế hoàn toàn công tắc hành trình (Limit Switch).



\---



\## 🛠 Công nghệ \& Linh kiện sử dụng

\* \*\*Vi điều khiển trung tâm:\*\* Module Wi-Fi ESP8266 NodeMCU CP2102.

\* \*\*Cơ cấu chấp hành:\*\* Động cơ DC giảm tốc N20 kèm Mạch cầu H DRV8833.

\* \*\*Khối cảm biến (I2C \& Analog):\*\* Module RTC DS3231, Cảm biến dòng INA219, Quang trở LDR.

\* \*\*Khối nguồn:\*\* Pin Li-po 3.7V, Mạch sạc TP4056, Mạch tăng áp MT3608 (lên 5V), IC hạ áp AMS1117 (xuống 3.3V).

\* \*\*Nền tảng Cloud:\*\* Blynk IoT.

\* \*\*Phần mềm thiết kế mạch:\*\* KiCad.



\---

