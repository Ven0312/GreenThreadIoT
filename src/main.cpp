#include <Arduino.h> // Bắt buộc phải có dòng này khi dùng VS Code
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>
#include "GravityTDS.h"
#include <OneWire.h>
#include <DallasTemperature.h>

// --- Cấu hình LCD I2C ---
LiquidCrystal_I2C lcd(0x27, 16, 2);  

// --- Cấu hình Cảm biến TDS ---
#define TdsSensorPin A1
GravityTDS gravityTds;

// --- Cấu hình Cảm biến Nhiệt độ DS18B20 ---
#define ONE_WIRE_BUS 2 
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

float temperature = 25.0;
float tdsValue = 0.0;

void setup()
{
    Serial.begin(115200);

    // Khởi tạo LCD
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("GreenThread IoT");
    delay(1000);
    lcd.clear();

    sensors.begin();
    
    // Cài đặt TDS
    gravityTds.setPin(TdsSensorPin);
    gravityTds.setAref(5.0); 
    gravityTds.setAdcRange(1024); 
    gravityTds.begin();
}

void loop()
{
    sensors.requestTemperatures(); 
    float currentTemp = sensors.getTempCByIndex(0);

    // Xử lý lỗi nhiệt độ (giá trị -127 là lỗi ngắt kết nối)
    if (currentTemp != -127.00 && currentTemp != 85.00) {
        temperature = currentTemp;
    } else {
        // Chỉ in lỗi ra Serial để debug, không in lên màn hình LCD cho đẹp
        Serial.println("Error: Sensor Disconnected (-127)"); 
    }

    gravityTds.setTemperature(temperature); 
    gravityTds.update(); 
    tdsValue = gravityTds.getTdsValue(); 

    // In ra Serial
    Serial.print("T: "); Serial.print(temperature);
    Serial.print(" | TDS: "); Serial.println(tdsValue);

    // Hiển thị LCD
    lcd.setCursor(0, 0);
    lcd.print("TDS: "); lcd.print(tdsValue, 0); lcd.print(" ppm    ");

    lcd.setCursor(0, 1);
    lcd.print("Temp: "); lcd.print(temperature, 1); lcd.print((char)223); lcd.print("C   ");

    delay(1000);
}