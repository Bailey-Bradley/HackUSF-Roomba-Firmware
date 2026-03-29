#include <Arduino.h>

#include "Roomba.h"
#include "WifiSetup.h"
#include "ControlServer.h"

#define WAKE_PIN 18


void setup() {
    Serial.begin(115200);
	wifiSetup();
	
	Roomba* roomba = new Roomba(16, 17, WAKE_PIN);
	ControlServer* server = new ControlServer(*roomba, 80, "/control");
}

void loop() {}