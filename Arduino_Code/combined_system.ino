#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// WiFi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Sensor Pins
#define VIBRATION_SENSOR D5
#define SOUND_SENSOR D6

// Output Pins
#define GREEN_LED D7
#define RED_LED D2
#define BUZZER D1

// Web Server
ESP8266WebServer server(80);

// Sensor Status
bool vibrationDetected = false;
bool soundDetected = false;

void handleRoot() {

  String page = "<html><head>";

  page += "<meta http-equiv='refresh' content='2'>";
  page += "<title>Acoustic and Vibration Monitoring</title>";

  page += "<style>";
  page += "body{font-family:Arial;text-align:center;background:#eef2f7;}";
  page += ".box{background:white;padding:25px;margin:30px auto;";
  page += "width:75%;border-radius:12px;}";
  page += "h1{color:#123456;}";
  page += "</style></head><body>";

  page += "<div class='box'>";

  page += "<h1>Industry 4.0 Monitoring System</h1>";

  page += "<h2>Acoustic & Vibration Alert System</h2>";

  page += "<h3>Vibration Status: ";

  page += vibrationDetected ? "DETECTED" : "NORMAL";

  page += "</h3>";

  page += "<h3>Sound Status: ";

  page += soundDetected ? "DETECTED" : "NORMAL";

  page += "</h3>";

  if (vibrationDetected || soundDetected) {

    page += "<h2 style='color:red;'>WARNING! ABNORMAL CONDITION</h2>";

  }
  else {

    page += "<h2 style='color:green;'>SYSTEM NORMAL</h2>";

  }

  page += "<p>Monitoring System Active</p>";

  page += "<p>Live Sensor Monitoring</p>";

  page += "</div></body></html>";

  server.send(200, "text/html", page);

}

void setup() {

  Serial.begin(115200);

  // Configure Sensors
  pinMode(VIBRATION_SENSOR, INPUT);
  pinMode(SOUND_SENSOR, INPUT);

  // Configure Outputs
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // Initial Conditions
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  Serial.println();
  Serial.println("Acoustic and Vibration Alert System");
  Serial.println("-----------------------------------");

  // Connect WiFi
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);

    Serial.print(".");

  }

  Serial.println();

  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");

  Serial.println(WiFi.localIP());

  // Start Web Server
  server.on("/", handleRoot);

  server.begin();

  Serial.println("Web Server Started");

}

void loop() {

  server.handleClient();

  // Read Sensor Values
  int vibration = digitalRead(VIBRATION_SENSOR);

  int sound = digitalRead(SOUND_SENSOR);

  // Detect Abnormal Conditions
  vibrationDetected = (vibration == LOW);

  soundDetected = (sound == LOW);

  // Display Sensor Information
  Serial.println("----------------------------");

  if (vibrationDetected) {

    Serial.println("VIBRATION: DETECTED");

  }
  else {

    Serial.println("VIBRATION: NORMAL");

  }

  if (soundDetected) {

    Serial.println("SOUND: DETECTED");

  }
  else {

    Serial.println("SOUND: NORMAL");

  }

  // Alert System
  if (vibrationDetected || soundDetected) {

    digitalWrite(GREEN_LED, LOW);

    digitalWrite(RED_LED, HIGH);

    digitalWrite(BUZZER, HIGH);

    Serial.println("WARNING: ABNORMAL CONDITION!");

  }

  else {

    digitalWrite(GREEN_LED, HIGH);

    digitalWrite(RED_LED, LOW);

    digitalWrite(BUZZER, LOW);

    Serial.println("SYSTEM STATUS: NORMAL");

  }

  delay(200);

}
