#include <Preferences.h>

Preferences preferences;

String readInput(const char* prompt) {
  Serial.println();
  Serial.println(prompt);

  while (Serial.available() > 0) {
    Serial.read();
  }

  while (Serial.available() == 0) {
    delay(20);
  }

  String value = Serial.readStringUntil('\n');
  value.trim();
  return value;
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(30000);
  delay(1500);

  Serial.println();
  Serial.println("===========================");
  Serial.println("Find My Remote Provisioning");
  Serial.println("===========================");
  Serial.println("Set Serial Monitor line ending to New Line.");

  String newWifiName =
      readInput("Enter your 2.4 GHz Wi-Fi network name:");

  String newWifiPassword =
      readInput("Enter your Wi-Fi password:");

  String newWebhookUrl =
      readInput("Enter the complete HTTPS webhook URL:");

  if (newWifiName.isEmpty()) {
    Serial.println("ERROR: Wi-Fi name was empty.");
    return;
  }

  if (newWifiPassword.isEmpty()) {
    Serial.println("ERROR: Wi-Fi password was empty.");
    return;
  }

  if (!newWebhookUrl.startsWith("https://")) {
    Serial.println("ERROR: Webhook must begin with https://");
    return;
  }

  if (newWebhookUrl.indexOf("/api/webhook/") < 0) {
    Serial.println("ERROR: URL does not contain /api/webhook/");
    return;
  }

  if (!preferences.begin("findmy", false)) {
    Serial.println("ERROR: Could not open Preferences.");
    return;
  }

  size_t ssidResult =
      preferences.putString("ssid", newWifiName);

  size_t passwordResult =
      preferences.putString("wifi_pass", newWifiPassword);

  size_t webhookResult =
      preferences.putString("webhook", newWebhookUrl);

  preferences.end();

  newWifiName = "";
  newWifiPassword = "";
  newWebhookUrl = "";

  if (ssidResult == 0 ||
      passwordResult == 0 ||
      webhookResult == 0) {
    Serial.println("ERROR: One or more values could not be saved.");
    return;
  }

  Serial.println();
  Serial.println("SUCCESS: All three values were saved.");
  Serial.println("You may now upload the FindMyRemote sketch.");
}

void loop() {
  delay(1000);
}