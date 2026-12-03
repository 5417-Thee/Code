// กำหนดขาอุปกรณ์
const int sensorPin = 34;    // ขาอ่านค่า Water Sensor
const int ledSafePin = 25;   // LED สีเขียว (ปลอดภัย)
const int ledMidPin = 26;    // LED สีเหลือง (ปานกลาง)
const int ledDangerPin = 27; // LED สีแดง (อันตราย)
const int buzzerPin = 32;    // ขา I/O ของโมดูล Passive Buzzer 3 ขา

// ค่าสอบเทียบ (Calibration)
const int dryValue = 0;            // ค่าตอนแห้งสนิท (0 cm)
const int maxWaterValue = 2200;    // ค่า Raw Value ตอนจุ่มน้ำมิด 3.78 cm (แก้ให้ตรงกับค่าจริง)
const float sensorLengthCM = 3.78; // ความยาวสูงสุดของแถบวัด (3.78 cm)

void setup() {
  Serial.begin(115200);

  pinMode(ledSafePin, OUTPUT);
  pinMode(ledMidPin, OUTPUT);
  pinMode(ledDangerPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  // ปิดไฟ LED และหยุดเสียงตอนเริ่มต้น
  digitalWrite(ledSafePin, LOW);
  digitalWrite(ledMidPin, LOW);
  digitalWrite(ledDangerPin, LOW);
  noTone(buzzerPin);

  delay(1000);
  Serial.println("ESP32D Water Monitor + Passive Buzzer Started...");
}

void loop() {
  int rawValue = analogRead(sensorPin);
  int constrainedValue = constrain(rawValue, dryValue, maxWaterValue);

  // แปลงค่าเป็นหน่วย cm (0.00 - 3.78 cm)
  float waterLevelCM = map(constrainedValue, dryValue, maxWaterValue, 0, sensorLengthCM * 100) / 100.0;

  Serial.print("Water Level: ");
  Serial.print(waterLevelCM, 2);
  Serial.print(" cm  |  Status: ");

  if (waterLevelCM <= 1.25) {
    // 1. ระดับปลอดภัย (0.00 - 1.25 cm)
    digitalWrite(ledSafePin, HIGH);
    digitalWrite(ledMidPin, LOW);
    digitalWrite(ledDangerPin, LOW);
    noTone(buzzerPin); // หยุดเสียง
    Serial.println("Safe (ปลอดภัย - ไฟเขียว)");
    delay(500);
  } 
  else if (waterLevelCM <= 2.50) {
    // 2. ระดับปานกลาง (1.26 - 2.50 cm)
    digitalWrite(ledSafePin, LOW);
    digitalWrite(ledMidPin, HIGH);
    digitalWrite(ledDangerPin, LOW);
    noTone(buzzerPin); // หยุดเสียง
    Serial.println("Medium (ปานกลาง - ไฟเหลือง)");
    delay(500);
  } 
  else {
    // 3. ระดับอันตราย (2.51 - 3.78 cm) -> ไฟแดงติด + ส่งเสียงความถี่ 2500Hz
    digitalWrite(ledSafePin, LOW);
    digitalWrite(ledMidPin, LOW);
    digitalWrite(ledDangerPin, HIGH);
    Serial.println("Danger (อันตราย - ไฟแดง + เสียงเตือน!)");

    // สร้างเสียงเตือนความถี่ 2500 Hz (เป็นย่านที่ลำโพง Buzzer ดังชัดเจนที่สุด)
    tone(buzzerPin, 2500);
    delay(200);
    noTone(buzzerPin);
    delay(200);
  }
}