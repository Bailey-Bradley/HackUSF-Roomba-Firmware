#include <ESPAsyncWebServer.h>

#include "Roomba.h"
#include "ControlServer.h"

enum ControlCode {
	DRIVE_FORWARD,
	DRIVE_BACKWARD,
	TURN_LEFT,
	TURN_RIGHT,
	STOP
};

ControlServer::ControlServer(Roomba& roomba, int port, char *socket_path): roomba(roomba), aws(port), socket(socket_path) {
    socket.onEvent([this](AsyncWebSocket *socket, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
        handleWsEvent(socket, client, type, arg, data, len);
    });

    aws.addHandler(&socket);
    aws.begin();
}

void ControlServer::handleWsEvent(AsyncWebSocket *socket, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
    if (type == WS_EVT_CONNECT) {
        Serial.println("Connected!!! Yay!!!");
    } else if (type == WS_EVT_DATA) {
        switch (data[0]) {
            case DRIVE_FORWARD:
                roomba.drive(500);
                Serial.print("Forward!");
                break;
            case DRIVE_BACKWARD:
                roomba.drive(-500);
                break;
            case TURN_LEFT:
                roomba.turn(1);
                break;
            case TURN_RIGHT:
                roomba.turn(-1);
                break;
            case STOP:
                roomba.stop();
                break;
            case DOCK:
                roomba.sendDockCommand();
                break;
        }

        Serial.printf("Data: %d", data[0]);
        client->text("Got it!!");
    }
}