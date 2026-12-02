
/*
  ESP32 Smart Light Monitoring and
  Automatic LED Control using LDR

  Board       : ESP32 DevKit V1
  LDR Input   : GPIO 34 (ADC)
  LED Output  : GPIO 18

  Developed by: Rajan Robotics
  Vision to Reality
*/

#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// Hardware pins
#define LDR_PIN 34
#define LED_PIN 18

// ADC configuration
const int ADC_MAX = 4095;

// Adjust this threshold after testing
const int LIGHT_THRESHOLD = 1800;

// Hysteresis prevents LED flickering
const int HYSTERESIS = 100;

// Web server
WebServer server(80);

// Sensor variables
int lightValue = 0;
int brightness = 0;

bool ledState = false;

unsigned long previousMillis = 0;
const unsigned long sampleInterval = 250;

// HTML dashboard
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>Rajan Robotics</title>

<style>

body {
  font-family: Arial;
  text-align: center;
  background: #eef2f7;
  padding: 15px;
}

.container {
  background: white;
  max-width: 400px;
  margin: auto;
  padding: 25px;
  border-radius: 15px;
  box-shadow: 0 3px 12px #aaa;
}

h1 {
  color: #d71920;
}

.value {
  font-size: 42px;
  font-weight: bold;
  color: #174ea6;
  margin: 20px;
}

.status {
  font-size: 22px;
  font-weight: bold;
  padding: 12px;
  border-radius: 10px;
}

.bar {
  background: #ddd;
  height: 22px;
  border-radius: 20px;
  overflow: hidden;
  margin: 20px 0;
}

.fill {
  background: #e5a000;
  height: 100%;
  width: 0%;
  transition: width 0.3s;
}

.footer {
  margin-top: 25px;
  color: #777;
}

</style>
</head>

<body>

<div class="container">

<h1>RAJAN ROBOTICS</h1>

<h2>Smart Light Monitoring</h2>

<p>Relative Brightness</p>

<div class="value">
<span id="brightness">--</span>%
</div>

<div class="bar">
<div class="fill" id="fill"></div>
</div>

<p>ADC Reading</p>

<h2 id="adc">----</h2>

<p>Ambient Condition</p>

<div class="status" id="condition">
Loading...
</div>

<p>LED Status</p>

<div class="status" id="led">
Loading...
</div>

<p id="connection">Connecting...</p>

<div class="footer">
Vision to Reality
</div>

</div>

<script>

function updateData() {

  fetch('/data')

  .then(response => response.json())

  .then(data => {

    document.getElementById("brightness").innerHTML =
      data.brightness;

    document.getElementById("adc").innerHTML =
      data.adc;

    document.getElementById("fill").style.width =
      data.brightness + "%";

    document.getElementById("condition").innerHTML =
      data.condition;

    document.getElementById("led").innerHTML =
      data.led;

    document.getElementById("connection").innerHTML =
      "Sensor Connected";

  })

  .catch(error => {

    document.getElementById("connection").innerHTML =
      "Connection Error";

  });

}

setInterval(updateData, 500);

updateData();

</script>

</body>
</html>
)rawliteral";

// Update sensor and LED
void readLightSensor() {

  lightValue = analogRead(LDR_PIN);

  // Relative brightness percentage
  brightness = map(
    lightValue,
    0,
    ADC_MAX,
    0,
    100
  );

  brightness = constrain(brightness, 0, 100);

  // Automatic LED control
  // Lower ADC reading means darker condition
  if (lightValue < LIGHT_THRESHOLD - HYSTERESIS) {

    ledState = true;

  }
  else if (lightValue > LIGHT_THRESHOLD + HYSTERESIS) {

    ledState = false;

  }

  digitalWrite(LED_PIN, ledState ? HIGH : LOW);

  // Serial Monitor output
  Serial.print("ADC: ");
  Serial.print(lightValue);

  Serial.print(" | Brightness: ");
  Serial.print(brightness);
  Serial.print("%");

  Serial.print(" | LED: ");
  Serial.println(ledState ? "ON" : "OFF");

}

// Main dashboard
void handleRoot() {

  server.send(200, "text/html", webpage);

}

// Sensor data endpoint
void handleData() {

  String condition = ledState ? "DARK" : "BRIGHT";
  String led = ledState ? "ON" : "OFF";

  String json = "{";

  json += "\"adc\":" + String(lightValue) + ",";
  json += "\"brightness\":" + String(brightness) + ",";
  json += "\"condition\":\"" + condition + "\",";
  json += "\"led\":\"" + led + "\"";

  json += "}";

  server.send(
    200,
    "application/json",
    json
  );

}

void setup() {

  Serial.begin(115200);

  pinMode(LDR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  analogReadResolution(12);

  digitalWrite(LED_PIN, LOW);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("Smart Light Monitoring System");
  Serial.println("--------------------------------");

  // Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);

  Serial.print("Wi-Fi Name: ");
  Serial.println(ssid);

  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Configure web server
  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();

  Serial.println("Web Server Started!");
  Serial.println("Open http://192.168.4.1");

}

void loop() {

  server.handleClient();

  // Periodic sensor sampling
  if (millis() - previousMillis >= sampleInterval) {

    previousMillis = millis();

    readLightSensor();

  }

}
