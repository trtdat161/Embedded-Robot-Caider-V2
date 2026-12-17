#include <ESP32Servo.h>

/* ------------------- biến ------------------- */

Servo khiuTay;
Servo CoTayCoTruc;
Servo CoTay;
Servo NgonTay1;
Servo NgonTay2;
Servo NgonTay3;
Servo KhopVaiServo;
Servo khopCoServo1;// khớp đầu(tức chuyển động phần cổ để làm đầu di chuyển)
Servo khopCoServo2;// khớp đầu(tức chuyển động phần cổ để làm đầu di chuyển)

int stepDelay = 20;
unsigned long lastUpdate = 0;

int angleCoTayCoKhop = 15;
int angleCoTay = 15;
int targetCoTayCoKhop = 65;
int targetCoTay = 110;

int dirCoTayCoKhop = 1;
int dirCoTay = 1;
/* --------------------------------------------- */

// ===== SETUP =====
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\nESP32 Caider");
  Serial.println("━━━━━━━━━━━━━━━━━━━━");
// ------------------------ KHỞI TẠO SERVO ----------------
  khiuTay.setPeriodHertz(50);
  khiuTay.attach(18, 500, 2400);

  CoTayCoTruc.setPeriodHertz(50);
  CoTayCoTruc.attach(33, 500, 2400);

  CoTay.setPeriodHertz(50);
  CoTay.attach(26, 500, 2400);

  // 3 ngón tay
  NgonTay1.setPeriodHertz(50);
  NgonTay1.attach(32, 500, 2400);

  NgonTay2.setPeriodHertz(50);
  NgonTay2.attach(25, 500, 2400);

  NgonTay3.setPeriodHertz(50);
  NgonTay3.attach(27, 500, 2400);

  KhopVaiServo.setPeriodHertz(50);
  KhopVaiServo.attach(17, 500, 2400);


  khopCoServo1.setPeriodHertz(50);
  khopCoServo1.attach(12, 500, 2400);

  khopCoServo2.setPeriodHertz(50);
  khopCoServo2.attach(19, 500, 2400);

  // set mặc định
  CoTayCoTruc.write(angleCoTayCoKhop);
  CoTay.write(angleCoTay);

  // Khởi tạo 3 ngón tay về vị trí đóng
  NgonTay1.write(35);
  NgonTay2.write(35);
  NgonTay3.write(35);

  // khớp vai servo đỏ
  KhopVaiServo.write(90);

  // khớp đầu(tức chuyển động phần cổ để làm đầu di chuyển)
  khopCoServo2.write(20);// quay dọc
  khopCoServo1.write(50);// quay ngang
  // ------------------------ end khởi tạo servo

  Serial.println("Sẵn sàng!");
  Serial.println("━━━━━━━━━━━━━━━━━━━━\n");
}

// ===== LOOP =====
void loop() {
}

// -------------------- code control -----------
void WaveHello(){
  for (int angle = 20; angle <= 105; angle++) {
    khopCoServo2.write(angle);
    delay(13);
  }

  delay(700);
  for (int angle = 50; angle <= 100; angle++) {
    khopCoServo1.write(angle);
    delay(13);
  }

  // servo đỏ khớp vai lên
  for (int angle = 90; angle >= 10; angle--) {
    KhopVaiServo.write(angle);
    delay(15);
  }
  delay(1000);
  // Khỉu tay lên
  for (int angle = 115; angle >= 0; angle--) {
    khiuTay.write(angle);
    delay(10);
  }
  delay(1000);

  chayCoTayTrongKhoang(2000);
  ServoNgontay();

  // Khỉu tay xuống
  for (int angle = 0; angle <= 115; angle++) {
    khiuTay.write(angle);
    delay(13);
  }
  delay(900);
  // servo đỏ khớp vai xuống
  for (int angle = 10; angle <= 90; angle++) {
    KhopVaiServo.write(angle);
    delay(15);
  }
  delay(1000);
  for (int angle = 100; angle >= 50; angle--) {
    khopCoServo1.write(angle);
    delay(13);
  }
  delay(1000);
  for (int angle = 105; angle >= 20; angle--) {
    khopCoServo2.write(angle);
    delay(13);
  }
}

void chayCoTayTrongKhoang(unsigned long thoiGian) {
  unsigned long start = millis();
  while(millis() - start < thoiGian) {
    ServoMillisCoTay();
    delay(1);
  }
}

void ServoMillisCoTay() {
  unsigned long now = millis();
  if(now - lastUpdate >= stepDelay) {
    lastUpdate = now;

    angleCoTayCoKhop += dirCoTayCoKhop;
    if(angleCoTayCoKhop >= targetCoTayCoKhop) {
      angleCoTayCoKhop = targetCoTayCoKhop;
      dirCoTayCoKhop = -1;
    } else if(angleCoTayCoKhop <= 15) {
      angleCoTayCoKhop = 15;
      dirCoTayCoKhop = 1;
    }
    CoTayCoTruc.write(angleCoTayCoKhop);

    angleCoTay += dirCoTay;
    if(angleCoTay >= targetCoTay) {
      angleCoTay = targetCoTay;
      dirCoTay = -1;
    } else if(angleCoTay <= 15) {
      angleCoTay = 15;
      dirCoTay = 1;
    }
    CoTay.write(angleCoTay);
  }
}

// Hàm ngón tay đúng
void ServoNgontay(){
  // MỞ ngón tay tuần tự
  for(int angle = 35; angle <= 115; angle++){
    NgonTay1.write(angle);
    delay(20);  // ← 10 → 20ms (khớp với 50Hz)
  }
  delay(100);

  for(int angle = 35; angle <= 108; angle++){
    NgonTay2.write(angle);
    delay(20);  // ← sửa
  }
  delay(100);

  for(int angle = 35; angle <= 100; angle++){
    NgonTay3.write(angle);
    delay(20);  // ← sửa
  }
  delay(100);

  // ĐÓNG ngón tay tuần tự
  for(int angle = 115; angle >= 35; angle--){
    NgonTay1.write(angle);
    delay(20);  // ← sửa
  }
  delay(100);

  for(int angle = 108; angle >= 35; angle--){
    NgonTay2.write(angle);
    delay(20);  // ← sửa
  }
  delay(100);

  for(int angle = 100; angle >= 35; angle--){
    NgonTay3.write(angle);
    delay(20);  // ← sửa
  }
  delay(100);
}