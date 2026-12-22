#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <Preferences.h>

constexpr uint8_t BUTTON_PIN = 2;

constexpr uint8_t BLUE_LED_PIN = 6;
constexpr uint8_t RED_LED_PIN = 14;
constexpr uint8_t GREEN_LED_PIN = 20;

constexpr unsigned long DEBOUNCE_MS = 50;
constexpr unsigned long REQUEST_COOLDOWN_MS = 3000;
constexpr unsigned long WIFI_TIMEOUT_MS = 15000;
constexpr unsigned long HTTP_TIMEOUT_MS = 12000;
constexpr unsigned long BLUE_BLINK_INTERVAL_MS = 300;

String wifiName;
String wifiPassword;
String webhookUrl;
String webhookHost;

bool configurationLoaded = false;
bool lastReading = HIGH;
bool stableButtonState = HIGH;

bool redErrorActive = false;
bool previousWiFiConnected = false;

unsigned long lastChangeTime = 0;
unsigned long lastRequestTime = 0;
unsigned long lastBlueBlinkTime = 0;
unsigned long lastWiFiCheckTime = 0;

enum BlueLedMode {
  BLUE_OFF,
  BLUE_BLINKING,
  BLUE_SOLID
};

BlueLedMode blueLedMode = BLUE_OFF;
bool blueLedOutput = false;

void setBlueLedMode(BlueLedMode newMode) {
  if (blueLedMode == newMode) {
    return;
  }

  blueLedMode = newMode;

  if (newMode == BLUE_OFF) {
    blueLedOutput = false;
    digitalWrite(BLUE_LED_PIN, LOW);
    Serial.println("Blue LED: off");
  } else if (newMode == BLUE_BLINKING) {
    blueLedOutput = true;
    digitalWrite(BLUE_LED_PIN, HIGH);
    lastBlueBlinkTime = millis();
    Serial.println("Blue LED: blinking");
  } else {
    blueLedOutput = true;
    digitalWrite(BLUE_LED_PIN, HIGH);
    Serial.println("Blue LED: solid");
  }
}

void updateBlueLed() {
  if (blueLedMode != BLUE_BLINKING) {
    return;
  }

  if (millis() - lastBlueBlinkTime >= BLUE_BLINK_INTERVAL_MS) {
    lastBlueBlinkTime = millis();
    blueLedOutput = !blueLedOutput;
    digitalWrite(
      BLUE_LED_PIN,
      blueLedOutput ? HIGH : LOW
    );
  }
}

void setRedError(bool active) {
  if (redErrorActive == active) {
    return;
  }

  redErrorActive = active;
  digitalWrite(RED_LED_PIN, active ? HIGH : LOW);

  if (active) {
    Serial.println("Red LED: error active");
  } else {
    Serial.println("Red LED: error cleared");
  }
}

String extractHost(const String& url) {
  int start = url.indexOf("://");

  if (start < 0) {
    return "";
  }

  start += 3;

  int end = url.indexOf('/', start);

  if (end < 0) {
    end = url.length();
  }

  return url.substring(start, end);
}

bool loadConfiguration() {
  Preferences preferences;

  if (!preferences.begin("findmy", true)) {
    Serial.println("ERROR: Could not open Preferences.");
    return false;
  }

  wifiName = preferences.getString("ssid", "");
  wifiPassword = preferences.getString("wifi_pass", "");
  webhookUrl = preferences.getString("webhook", "");

  preferences.end();

  if (wifiName.length() == 0) {
    Serial.println("ERROR: Wi-Fi name is missing.");
    return false;
  }

  if (wifiPassword.length() == 0) {
    Serial.println("ERROR: Wi-Fi password is missing.");
    return false;
  }

  if (!webhookUrl.startsWith("https://")) {
    Serial.println("ERROR: HTTPS webhook URL is missing.");
    return false;
  }

  webhookHost = extractHost(webhookUrl);

  if (webhookHost.length() == 0) {
    Serial.println("ERROR: Could not identify webhook hostname.");
    return false;
  }

  Serial.println("Provisioning data found.");
  Serial.println("Secret values will not be displayed.");

  return true;
}

void printWiFiDiagnostics() {
  Serial.println();
  Serial.println("----- Wi-Fi diagnostics -----");

  Serial.print("Network: ");
  Serial.println(WiFi.SSID());

  Serial.print("Signal strength: ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");

  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());

  Serial.print("Gateway: ");
  Serial.println(WiFi.gatewayIP());

  Serial.print("Subnet mask: ");
  Serial.println(WiFi.subnetMask());

  Serial.print("DNS server: ");
  Serial.println(WiFi.dnsIP());

  Serial.print("Webhook host: ");
  Serial.println(webhookHost);

  Serial.println("----------------------------");
  Serial.println();
}

bool connectToWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    setBlueLedMode(BLUE_SOLID);
    return true;
  }

  Serial.println("Starting Wi-Fi...");
  setBlueLedMode(BLUE_BLINKING);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(wifiName.c_str(), wifiPassword.c_str());

  unsigned long startTime = millis();
  unsigned long lastDotTime = 0;

  while (
    WiFi.status() != WL_CONNECTED &&
    millis() - startTime < WIFI_TIMEOUT_MS
  ) {
    updateBlueLed();

    if (millis() - lastDotTime >= 500) {
      lastDotTime = millis();
      Serial.print(".");
    }

    delay(5);
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Wi-Fi connected.");
    setBlueLedMode(BLUE_SOLID);
    printWiFiDiagnostics();
    return true;
  }

  Serial.print("Wi-Fi failed. Status code: ");
  Serial.println(WiFi.status());

  setBlueLedMode(BLUE_OFF);
  setRedError(true);

  return false;
}

bool runConnectionDiagnostics() {
  Serial.println("----- Server diagnostics -----");

  IPAddress serverAddress;

  Serial.print("Resolving hostname: ");
  Serial.println(webhookHost);

  int dnsResult = WiFi.hostByName(
    webhookHost.c_str(),
    serverAddress
  );

  if (dnsResult != 1) {
    Serial.println("DNS resolution failed.");
    Serial.println("------------------------------");
    setRedError(true);
    return false;
  }

  Serial.print("Resolved IP: ");
  Serial.println(serverAddress);

  Serial.println("Testing TLS connection to port 443...");

  WiFiClientSecure probeClient;

  /*
    Existing proof-of-concept TLS behavior is preserved.
    Proper certificate verification can be added separately.
  */
  probeClient.setInsecure();
  probeClient.setTimeout(8000);

  bool connected = probeClient.connect(
    webhookHost.c_str(),
    443
  );

  if (!connected) {
    Serial.println("TLS connection to port 443 failed.");
    probeClient.stop();
    Serial.println("------------------------------");
    setRedError(true);
    return false;
  }

  Serial.println("TLS connection to port 443 succeeded.");
  probeClient.stop();

  Serial.println("------------------------------");
  return true;
}

void triggerFindMy() {
  if (!configurationLoaded) {
    Serial.println("Cannot send request: configuration is missing.");
    setRedError(true);
    return;
  }

  if (
    lastRequestTime != 0 &&
    millis() - lastRequestTime < REQUEST_COOLDOWN_MS
  ) {
    Serial.println("Button cooldown active.");
    return;
  }

  lastRequestTime = millis();

  if (!connectToWiFi()) {
    return;
  }

  if (!runConnectionDiagnostics()) {
    Serial.println("Request cancelled because diagnostics failed.");
    return;
  }

  Serial.println("Sending Find My HTTPS request...");

  WiFiClientSecure secureClient;

  /*
    Existing proof-of-concept TLS behavior is preserved.
    Proper certificate verification can be added separately.
  */
  secureClient.setInsecure();
  secureClient.setTimeout(HTTP_TIMEOUT_MS);

  HTTPClient https;

  https.setConnectTimeout(HTTP_TIMEOUT_MS);
  https.setTimeout(HTTP_TIMEOUT_MS);

  if (!https.begin(secureClient, webhookUrl)) {
    Serial.println("ERROR: Could not initialize HTTPS.");
    setRedError(true);
    return;
  }

  https.addHeader(
    "Content-Type",
    "application/json"
  );

  unsigned long requestStart = millis();
  int statusCode = https.POST("{}");
  unsigned long requestDuration = millis() - requestStart;

  Serial.print("HTTP status: ");
  Serial.println(statusCode);

  Serial.print("Request duration: ");
  Serial.print(requestDuration);
  Serial.println(" ms");

  if (statusCode < 0) {
    String errorMessage =
        HTTPClient::errorToString(statusCode);

    Serial.print("HTTPS error: ");
    Serial.println(errorMessage);
  }

  https.end();

  if (statusCode >= 200 && statusCode < 300) {
    Serial.println("SUCCESS: Find My request accepted.");
    setRedError(false);
  } else {
    Serial.println("ERROR: Find My request failed.");
    setRedError(true);
  }
}

void monitorWiFiStatus() {
  if (millis() - lastWiFiCheckTime < 250) {
    return;
  }

  lastWiFiCheckTime = millis();

  bool currentlyConnected =
      WiFi.status() == WL_CONNECTED;

  if (currentlyConnected == previousWiFiConnected) {
    return;
  }

  previousWiFiConnected = currentlyConnected;

  if (currentlyConnected) {
    Serial.println("Wi-Fi connection restored.");
    setBlueLedMode(BLUE_SOLID);
  } else {
    Serial.println("Wi-Fi connection lost.");
    setBlueLedMode(BLUE_OFF);
    setRedError(true);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(BLUE_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  digitalWrite(BLUE_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);

  // Firmware has started and the main program is running.
  digitalWrite(GREEN_LED_PIN, HIGH);

  delay(1500);

  Serial.println();
  Serial.println("==============================");
  Serial.println("Find My Remote diagnostic build");
  Serial.println("==============================");
  Serial.println("Green LED: power and firmware active");

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  configurationLoaded = loadConfiguration();

  if (!configurationLoaded) {
    Serial.println("Run the provisioning sketch again.");
    setRedError(true);
    return;
  }

  if (connectToWiFi()) {
    previousWiFiConnected = true;
    Serial.println("Find My remote is ready.");
    Serial.println("Press the metal button.");
  } else {
    previousWiFiConnected = false;
    Serial.println("Initial Wi-Fi connection failed.");
  }
}

void loop() {
  updateBlueLed();
  monitorWiFiStatus();

  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastReading = reading;
    lastChangeTime = millis();
  }

  if (
    millis() - lastChangeTime >= DEBOUNCE_MS &&
    reading != stableButtonState
  ) {
    stableButtonState = reading;

    if (stableButtonState == LOW) {
      Serial.println();
      Serial.println("Button press detected.");
      triggerFindMy();
    }
  }

  delay(5);
}