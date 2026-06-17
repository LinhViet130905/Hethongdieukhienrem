// HE THONG REM CUA THONG MINH - ESP8266 NODEMCU

#define BLYNK_TEMPLATE_ID           "TMPL6tA0mvXrj"
#define BLYNK_TEMPLATE_NAME         "He Thong Rem Cua"
#define BLYNK_AUTH_TOKEN            "Vp6reMK2zpxccSgGxb0v1yrS_SvlGvDY"

// cac thu vien
#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <RTClib.h>
#include <Adafruit_INA219.h>

// wifi
char ssid[] = "Kim Ngan";
char pass[] = "19811977";

// cáu hình chân
#define MOTOR_IN1  D5
#define MOTOR_IN2  D6
#define LDR_PIN    A0
#define WIFI_LED   D0

// trạng thaasi của hẹ thống, thủ công, theo anh sáng, thời gian
#define MODE_MANUAL    0
#define MODE_LIGHT     1
#define MODE_TIME      2

#define CURTAIN_STOPPED 0
#define CURTAIN_OPENING 1
#define CURTAIN_CLOSING 2
#define CURTAIN_OPENED  3
#define CURTAIN_CLOSED  4

int      system_mode     = MODE_MANUAL;
int      curtain_state   = CURTAIN_STOPPED;

int      light_value     = 0;
const int light_threshold = 500;   // ngưỡng sáng
int      hysteresis      = 50;
float    bus_voltage     = 0.0;
float    current_mA      = 0.0;

// thời gian hẹn giờ
int open_hour  = 6,  open_min = 30;
int close_hour = 18, close_min = 30;
bool schedule_open_done  = false;
bool schedule_close_done = false;

// thời gian chờ
unsigned long last_ldr_read     = 0;
unsigned long last_rtc_read     = 0;
unsigned long last_blynk_update  = 0;
unsigned long motor_start_time   = 0;
unsigned long last_led_blink     = 0;
bool led_state = false;
const unsigned long LDR_READ_INTERVAL    = 500;
const unsigned long RTC_READ_INTERVAL    = 1000;
const unsigned long BLYNK_UPDATE_INTERVAL = 1000;
const unsigned long MOTOR_TIMEOUT_MS      = 15000;

RTC_DS3231 rtc;
Adafruit_INA219 ina219;
DateTime now;
bool rtc_available = false;

// các hàm điêu khiển đọng cơ

void openMotor() { // hàm mở
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
  curtain_state = CURTAIN_OPENING;
  motor_start_time = millis();
  schedule_open_done = false;
  schedule_close_done = false;
  Blynk.virtualWrite(V14, "Dang Mo...");
}

void closeMotor() { // hàm đóng
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, HIGH);
  curtain_state = CURTAIN_CLOSING;
  motor_start_time = millis();
  schedule_open_done = false;
  schedule_close_done = false;
  Blynk.virtualWrite(V14, "Dang Dong...");
}

void stopMotor() { // hàm dừng
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
  if (curtain_state == CURTAIN_OPENING)      curtain_state = CURTAIN_OPENED;
  else if (curtain_state == CURTAIN_CLOSING) curtain_state = CURTAIN_CLOSED;
  else                                          curtain_state = CURTAIN_STOPPED;
  Blynk.virtualWrite(V14, "Da Dung");
}

void updateWifiLed() {
  unsigned long current_ms = millis();
  // Neu Blynk da ket noi  led sang
  if (Blynk.connected()) {
    digitalWrite(WIFI_LED, HIGH);
    return;
  }
  // Neu mat WiFi/Blynk -led nhap nhay
  if (current_ms - last_led_blink >= 500) {
    last_led_blink = current_ms;
    led_state = !led_state;
    digitalWrite(WIFI_LED, led_state ? HIGH : LOW);
  }
}

// các widget trên Blynk cloud đã tạo
BLYNK_WRITE(V0) {
  if (param.asInt() == 1) openMotor();
}
BLYNK_WRITE(V1) {
  if (param.asInt() == 1) closeMotor();
}
BLYNK_WRITE(V2) {
  if (param.asInt() == 1) stopMotor();
}

BLYNK_WRITE(V3) { // chọn chế độ
  int new_mode = param.asInt();
  if (new_mode < 0 || new_mode > 2) return;
  if (new_mode == system_mode) return;
  stopMotor();
  delay(200);
  openMotor();
  unsigned long t = millis();
  while (curtain_state == CURTAIN_OPENING && (millis() - t) < 15000) {
    Blynk.run();
    yield();
    if (millis() - motor_start_time > MOTOR_TIMEOUT_MS) {
      stopMotor();
    }
  }
  stopMotor();
  delay(200);
  system_mode = new_mode;
  schedule_open_done = false;
  schedule_close_done = false;

  String modeStr = (system_mode == MODE_MANUAL) ? "Manual" :
                   (system_mode == MODE_LIGHT)  ? "Light Auto" : "Time Auto";
  Blynk.virtualWrite(V14, "Da Dung (" + modeStr + ")");
  Serial.print("Chuyen sang che do: "); 
  Serial.println(modeStr);
}

BLYNK_CONNECTED() {
  Blynk.syncVirtual(V3);
}

void setup() {
  // ban đầu hệ thống sau khi nạp code chưa chạy được
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
  pinMode(WIFI_LED, OUTPUT);
  digitalWrite(WIFI_LED, LOW);
  curtain_state = CURTAIN_STOPPED;

  Serial.begin(9600);
  Wire.begin(D2, D1);  
  // . Khoi tao DS3231
  if (!rtc.begin()) {
    Serial.println("Khong tim thay DS3231!");
    rtc_available = false;
  } else {
    rtc_available = true;
    if (rtc.lostPower()) {
      Serial.println("DS3231 mat nguon → dat lai gio tu may tinh");
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
  }
  // Khoi tao INA219
  if (!ina219.begin()) {
    Serial.println("Khong tim thay INA219!");
  } else {
    ina219.setCalibration_16V_400mA();
  }

  // KET NOI WIFI +
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // 5. Gui trang thai ban dau len Blynk 
  Blynk.virtualWrite(V11, light_value * 4);
  Blynk.virtualWrite(V14, "Da Dung (Manual)");      // V14 = Label → che do hien tai
  // Blynk.virtualWrite(V3, 0);                 // V3 = Segmented → dat ve che do Manual

  Serial.println("He thong san sang! (Dong co O TRANG THAI DUNG)");
  Serial.print("Nguong sang hardcode: ");
  Serial.println(light_threshold);
}

void loop() {
  Blynk.run();  
  updateWifiLed();
  unsigned long current_ms = millis();

  // đọc cảm biến LDR
  if (current_ms - last_ldr_read >= LDR_READ_INTERVAL) {
    last_ldr_read = current_ms;
    light_value = analogRead(LDR_PIN);  
    Blynk.virtualWrite(V11, light_value * 4);
  }

  // đọc DS3231
  if (current_ms - last_rtc_read >= RTC_READ_INTERVAL) {
    last_rtc_read = current_ms;
    if (rtc_available) {
      now = rtc.now();
      // Reset flag khi chuyen sang ngay moi
      static int last_day = 0;
      if (now.day() != last_day) {
        schedule_open_done = false;
        schedule_close_done = false;
        last_day = now.day();
      }
    }
    // Doc INA219 (bao ve dong co)
    bus_voltage = ina219.getBusVoltage_V();
    current_mA  = ina219.getCurrent_mA();
  }

  // Timeout dong co (bao ve)
  if ((curtain_state == CURTAIN_OPENING || curtain_state == CURTAIN_CLOSING)
      && (current_ms - motor_start_time > MOTOR_TIMEOUT_MS)) {
    stopMotor();
  }

  // Bao ve phan cung: neu dong qua cao → dung lai
  if (current_mA > 2000 && (curtain_state == CURTAIN_OPENING || curtain_state == CURTAIN_CLOSING)) {
    stopMotor();
    Blynk.virtualWrite(V14, "LOI: Dong cao!");
  }

  // các chế độ 
  if (system_mode == MODE_LIGHT) {
    if (curtain_state == CURTAIN_STOPPED || curtain_state == CURTAIN_OPENED || curtain_state == CURTAIN_CLOSED) {
      // Troi SANG (LDR cao → gia tri cao) → dong rem (che nang)
      if (light_value > light_threshold + hysteresis && curtain_state != CURTAIN_CLOSED && curtain_state != CURTAIN_CLOSING) {
        closeMotor();
      }
      //  gia tri LDR doc duoc thap,mo rem
      else if (light_value < light_threshold - hysteresis && curtain_state != CURTAIN_OPENED && curtain_state != CURTAIN_OPENING) {
        openMotor();
      }
    }
  }

  if (system_mode == MODE_TIME && rtc_available) {
    int cur_min_total = now.hour() * 60 + now.minute();
    int open_min_total  = open_hour  * 60 + open_min;
    int close_min_total = close_hour * 60 + close_min;

    if (cur_min_total == open_min_total && !schedule_open_done && curtain_state != CURTAIN_OPENED) {
      openMotor();
      schedule_open_done = true;
    }
    if (cur_min_total == close_min_total && !schedule_close_done && curtain_state != CURTAIN_CLOSED) {
      closeMotor();
      schedule_close_done = true;
    }
  }

  // đưa lên blyynk mỗi 1s
  if (current_ms - last_blynk_update >= BLYNK_UPDATE_INTERVAL) {
    last_blynk_update = current_ms;

    String status;
    switch (curtain_state) {
      case CURTAIN_STOPPED: status = "Da Dung";     break;
      case CURTAIN_OPENING: status = "Dang Mo..."; break;
      case CURTAIN_CLOSING: status = "Dang Dong..."; break;
      case CURTAIN_OPENED:  status = "Da Mo";       break;
      case CURTAIN_CLOSED:  status = "Da Dong";     break;
      default:              status = "Unknown";
    }

    String modeStr = (system_mode == MODE_MANUAL) ? "Manual" :
                     (system_mode == MODE_LIGHT)  ? "Light Auto" : "Time Auto";

    // Gui ca trang thai va che do len
    String displayStr = status + " (" + modeStr + ")";
    Blynk.virtualWrite(V14, displayStr);

    // === THÊM: Gửi thời gian lên V15 ===
    if (rtc_available) {
      char timeStr[25];
      sprintf(timeStr, "%02d:%02d:%02d  %02d/%02d/%04d", 
              now.hour(), now.minute(), now.second(),
              now.day(), now.month(), now.year());
      Blynk.virtualWrite(V15, timeStr);
    } else {
      Blynk.virtualWrite(V15, "RTC Error");
    }

    // Debug Serial
    Serial.print("Mode: " + modeStr + " | LDR: ");
    Serial.print(light_value);
    Serial.print(" | Status: ");
    Serial.println(status);
  }
}