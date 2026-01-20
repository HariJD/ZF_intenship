#include <Wire.h>

// Adjusted Pins for ESP32
const int trigPin = 5;
const int echoPin = 18;
const int flowSensorPin = 4;
const int relayPin = 15;
const int voltageSensorPin = 34;  // Use ADC1 channel pin (GPIO34 is input-only)

// Water Flow Variables
volatile int pulseCount = 0;
float flowRate = 0.0;
unsigned long lastTime = 0;
const float calibrationFactor = 7.5;

// SHT25 I2C Address
#define SHT25_ADDR 0x40  

void IRAM_ATTR countPulses() {
    pulseCount++;
}

void setup() {
    Serial.begin(9600);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    pinMode(flowSensorPin, INPUT_PULLUP);
    pinMode(relayPin, OUTPUT);
    
    attachInterrupt(digitalPinToInterrupt(flowSensorPin), countPulses, RISING);
    
    Wire.begin();  // Use default SDA (21) and SCL (22) on ESP32
    Serial.println("System Initialized!");

    digitalWrite(relayPin, LOW);
}

void loop() {
    float distance = readDistance();
    float voltage = readVoltage();
    float temperature = readTemperature();
    float humidity = readHumidity();

    if (millis() - lastTime > 1000) {
        flowRate = (pulseCount / calibrationFactor);
        pulseCount = 0;
        lastTime = millis();
    }

    Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");
    Serial.print("Water Flow: "); Serial.print(flowRate); Serial.println(" L/min");
    Serial.print("Temperature: "); Serial.print(temperature); Serial.println(" °C");
    Serial.print("Humidity: "); Serial.print(humidity); Serial.println(" %");
    Serial.print("Voltage: "); Serial.print(voltage); Serial.println(" V");

    checkConditions();

    Serial.println("------------------------");
    delay(1000);
}

// **Ultrasonic Sensor**
float readDistance() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 50000);
    if (duration == 0) {
        Serial.println("Error: No echo detected!");
        return -1;
    }
    return (duration * 0.034 / 2);
}

// **Humidity**
float readHumidity() {
    Wire.beginTransmission(SHT25_ADDR);
    Wire.write(0xE5);
    Wire.endTransmission(false);

    Wire.requestFrom(SHT25_ADDR, 2);
    if (Wire.available() < 2) {
        Serial.println("Error: SHT25 No Data (Humidity)");
        return -99;
    }

    uint16_t humRaw = (Wire.read() << 8) | (Wire.read() & 0xFC);
    float humidity = -6 + (125.0 * humRaw / 65536.0);  
    return constrain(humidity, 0, 100);
}

// **Temperature**
float readTemperature() {
    Wire.beginTransmission(SHT25_ADDR);
    Wire.write(0xE3);
    Wire.endTransmission(false);

    Wire.requestFrom(SHT25_ADDR, 2);
    if (Wire.available() < 2) {
        Serial.println("Error: SHT25 No Data (Temperature)");
        return -99;
    }

    uint16_t tempRaw = (Wire.read() << 8) | (Wire.read() & 0xFC);
    return -46.85 + (175.72 * tempRaw / 65536.0);
}

// **Voltage**
float readVoltage() {
    int rawValue = analogRead(voltageSensorPin);
    float voltage = (rawValue / 4095.0) * 3.3;
    
    // Assuming voltage divider scales 0-310V AC to 0–3.3V DC
    return voltage * (310.0 / 3.3);
}

// **Relay Control Logic**
void checkConditions() {
    float temperature = readTemperature();
    float humidity = readHumidity();
    float voltage = readVoltage();

    if (temperature == -99 || humidity == -99) {
        Serial.println("Machine OFF: SHT25 Read Failed!");
        digitalWrite(relayPin, LOW);
        return;
    }

    if (humidity < 65) {
        Serial.println("Machine OFF: Humidity too low!");
        digitalWrite(relayPin, LOW);
    } else if (temperature < 15 || temperature > 40) {
        Serial.println("Machine OFF: Temperature out of range!");
        digitalWrite(relayPin, LOW);
    } else if (voltage < 150 || voltage > 200) {
        Serial.println("Machine OFF: Voltage out of range!");
        digitalWrite(relayPin, LOW);
    } else {
        Serial.println("Machine ON");
        digitalWrite(relayPin, HIGH);
    }
}
