#pragma once
#include <ESPAsyncWebServer.h>
#include "Roomba.h"

class ControlServer {
private:
	AsyncWebServer aws;
	AsyncWebSocket socket;
	Roomba& roomba;

public:
	ControlServer(Roomba& roomba, int port, char *socket_path);

	void handleWsEvent(AsyncWebSocket *socket, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len);
};