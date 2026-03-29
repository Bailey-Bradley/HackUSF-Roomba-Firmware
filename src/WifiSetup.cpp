#include <Arduino.h>
#include <WiFi.h>

const char *ssid = "bailey_ifon";
const char *passwd = "yayayaya";

void wifiSetup() {

	Serial.print("\nConnecting");

	WiFi.setAutoReconnect(true);
	WiFi.persistent(true);
	WiFi.begin(ssid, passwd);

	while (WiFi.status() != WL_CONNECTED) {
		Serial.print(".");
		Serial.print(WiFi.status());
		delay(1000);
	}

	Serial.printf("Connected at: %s", WiFi.localIP().toString());

	WiFi.onEvent([](WiFiEvent_t event) {
		if (event == ARDUINO_EVENT_WIFI_STA_DISCONNECTED) {
			Serial.println("Disconnected. Reconnecting...");
			WiFi.begin(ssid, passwd);
		}
	});
}