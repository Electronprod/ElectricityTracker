#include <Arduino.h>
#include <SoftwareSerial.h>
#include <dhtnew.h>

const String PHONE_NUMBER = "+xxx";
const String REPORT_COMMAND = "report";

#define ELECTRICITY_CHECK_PIN 2
static DHTNEW dht(9); // DATA DHT22
static SoftwareSerial sim800(6, 5);

static void sendSMS(const String &phone, const String &text) {
    Serial.println("Sending: " + text);
    sim800.println("AT+CMGF=1");
    delay(500);
    sim800.print("AT+CMGS=\"");
    sim800.print(phone);
    sim800.println("\"");
    delay(500);
    sim800.print(text);
    delay(500);
    sim800.write(26); // Ctrl+Z
    delay(3000);
}

void setup() {
    Serial.begin(9600);
    sim800.begin(9600);
    pinMode(ELECTRICITY_CHECK_PIN, INPUT);

    Serial.println("Waiting for SIM800...");
    delay(10000);

    sim800.println("AT");
    delay(500);
    sim800.println("AT+CPIN?");
    delay(500);
    sim800.println("AT+CREG?");
    delay(500);
    sim800.println("AT+CMGF=1");
    delay(500);
    sim800.println("AT+CNMI=1,2,0,0,0");
    delay(500);

    while (sim800.available()) {
        Serial.write(sim800.read());
    }

    sendSMS(PHONE_NUMBER, "Electricity availability tracker is ready!");
}

static void readAndSendReport() {
    for (int i = 0; i < 5; i++) {
        const int chk = dht.read();
        if (chk == DHTLIB_OK) {
            const float humidity = dht.getHumidity();
            const float temperature = dht.getTemperature();
            sendSMS(PHONE_NUMBER, "Humidity: " + String(humidity, 1) + "%, Temp: " + String(temperature, 1) + "C");
            return;
        }
        Serial.println("Error reading DHT sensor.");
        delay(2000);
    }
    sendSMS(PHONE_NUMBER, "Error: DHT22 sensor is not responding!");
}

static bool alreadyReported = false;

void loop() {
    // REPORT on SMS
    if (sim800.available()) {
        String response = sim800.readString();
        Serial.println("Received SMS: ");
        Serial.println(response);
        response.toLowerCase();
        if (response.indexOf(REPORT_COMMAND) != -1) {
            readAndSendReport();
        }
    }
    // SEND SMS ON ELECTRICITY PROBLEMS
    const bool isPowered = digitalRead(ELECTRICITY_CHECK_PIN);
    if (!isPowered && !alreadyReported) {
        sendSMS(PHONE_NUMBER, "NO ELECTRICITY!!!");
        alreadyReported = true;
    } else if (isPowered && alreadyReported) {
        sendSMS(PHONE_NUMBER, "ELECTRICITY RESTORED");
        alreadyReported = false;
    }
}
