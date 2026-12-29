// Arduino IDE code: 2 INA219 sensors read the voltage and current from the 2 panels, cumulative energy gets calculated for each panel and sends both to influxdb. Grafana fetches the values
// from Influxdb and displays the graphs on the same plot.
#include <SPI.h>
#include <Ethernet.h>
#include <Wire.h>
#include <Adafruit_INA219.h>

// --- Hardware Pin Definitions ---
#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 22
#define W5500_CS_PIN 5

// INA219 I2C Addresses
#define INA219_ADDR_40 0x40
#define INA219_ADDR_41 0x41

Adafruit_INA219 ina219_40(INA219_ADDR_40);
Adafruit_INA219 ina219_41(INA219_ADDR_41);

// --- Network & InfluxDB v2 Config ---
byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };
IPAddress ip(192, 168, 1, 100);          // Static IP for ESP32 (W5500)
IPAddress serverIP(192, 168, 1, 5);     // Matches Windows Ethernet adapter IPv4
IPAddress dnsServer(192, 168, 1, 5);
IPAddress gateway(192, 168, 1, 5);
IPAddress subnet(255, 255, 255, 0);
const uint16_t influxPort = 8086;

const char* INFLUX_ORG    = "edi_project";
const char* INFLUX_BUCKET = "sensor_data";
const char* INFLUX_TOKEN  = "Influxdb_api_token";

EthernetClient ethClient;

double cumulativeEnergy_uWh_40 = 0.0;
double cumulativeEnergy_uWh_41 = 0.0;
unsigned long lastStreamTime = 0;

bool writeInfluxLineProtocol(const char* sensorTag, double energyUWh) {
  if (!ethClient.connect(serverIP, influxPort)) {
    Serial.print("Connection to InfluxDB failed at ");
    Serial.print(serverIP);
    Serial.print(":");
    Serial.println(influxPort);
    return false;
  }

  char payload[256];
  snprintf(
    payload,
    sizeof(payload),
    "ina219,sensor=%s energy_uWh=%.3f",
    sensorTag,
    energyUWh
  );

  ethClient.print("POST /api/v2/write?org=");
  ethClient.print(INFLUX_ORG);
  ethClient.print("&bucket=");
  ethClient.print(INFLUX_BUCKET);
  ethClient.print("&precision=ms HTTP/1.1\r\n");
  ethClient.print("Host: ");
  ethClient.print(serverIP);
  ethClient.print(":");
  ethClient.print(influxPort);
  ethClient.print("\r\n");
  ethClient.print("Authorization: Token ");
  ethClient.print(INFLUX_TOKEN);
  ethClient.print("\r\n");
  ethClient.print("Content-Type: text/plain; charset=utf-8\r\n");
  ethClient.print("Content-Length: ");
  ethClient.print(strlen(payload));
  ethClient.print("\r\nConnection: close\r\n\r\n");
  ethClient.print(payload);

  unsigned long timeout = millis();
  while (ethClient.connected() && millis() - timeout < 3000) {
    if (ethClient.available()) {
      String statusLine = ethClient.readStringUntil('\n');
      Serial.print("[Influx ");
      Serial.print(sensorTag);
      Serial.print("] ");
      Serial.println(statusLine);
      ethClient.stop();
      return (statusLine.indexOf("204") != -1);
    }
  }

  ethClient.stop();
  Serial.println("[Influx] Response timeout");
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, 100000);

  if (!ina219_40.begin(&Wire)) {
    Serial.println("Failed to find INA219 at 0x40");
  } else {
    Serial.println("INA219 initialized at 0x40");
  }

  if (!ina219_41.begin(&Wire)) {
    Serial.println("Failed to find INA219 at 0x41");
  } else {
    Serial.println("INA219 initialized at 0x41");
  }

  ina219_40.setCalibration_16V_400mA();
  ina219_41.setCalibration_16V_400mA();

  Ethernet.init(W5500_CS_PIN);
  Ethernet.begin(mac, ip, dnsServer, gateway, subnet);
  delay(1000);

  if (Ethernet.hardwareStatus() == EthernetNoHardware) {
    Serial.println("[FAIL] W5500 not detected");
  } else if (Ethernet.linkStatus() == LinkOFF) {
    Serial.println("[WARN] Ethernet link is OFF");
  } else {
    Serial.print("ESP32 Ethernet IP: ");
    Serial.println(Ethernet.localIP());
  }

  lastStreamTime = millis();
}

void loop() {
  unsigned long currentTime = millis();
  unsigned long elapsedMs = currentTime - lastStreamTime;

  if (elapsedMs >= 1000) {
    float voltage40 = ina219_40.getBusVoltage_V();
    float voltage41 = ina219_41.getBusVoltage_V();

    float current40 = ina219_40.getCurrent_mA();
    float current41 = ina219_41.getCurrent_mA();

    if (voltage40 < 0.0f) voltage40 = 0.0f;
    if (voltage41 < 0.0f) voltage41 = 0.0f;
    if (current40 < 0.0f) current40 = 0.0f;
    if (current41 < 0.0f) current41 = 0.0f;

    float power40 = voltage40 * current40;
    float power41 = voltage41 * current41;

    double deltaHours = (double)elapsedMs / 3600000.0;
    cumulativeEnergy_uWh_40 += (double)power40 * deltaHours * 1000.0;
    cumulativeEnergy_uWh_41 += (double)power41 * deltaHours * 1000.0;

    Serial.print("0x40: ");
    Serial.print(voltage40, 3);
    Serial.print("V, ");
    Serial.print(current40, 2);
    Serial.print("mA, ");
    Serial.print(cumulativeEnergy_uWh_40, 2);
    Serial.print(" uWh || 0x41: ");
    Serial.print(voltage41, 3);
    Serial.print("V, ");
    Serial.print(current41, 2);
    Serial.print("mA, ");
    Serial.print(cumulativeEnergy_uWh_41, 2);
    Serial.println(" uWh");

    bool ok40 = writeInfluxLineProtocol("0x40", cumulativeEnergy_uWh_40);
    bool ok41 = writeInfluxLineProtocol("0x41", cumulativeEnergy_uWh_41);

    if (!ok40 || !ok41) {
      Serial.println("InfluxDB write failed for one or both sensors");
    }

    lastStreamTime = currentTime;
  }
}
