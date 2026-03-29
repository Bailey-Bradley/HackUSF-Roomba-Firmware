#include <Arduino.h>
#include "Roomba.h"
#include "Utils.h"

Roomba::Roomba(int rx_pin, int tx_pin, int wake_pin): wake_pin(wake_pin) {
    Serial2.begin(115200, SERIAL_8N1, rx_pin, tx_pin);

    start();
    full();

    wakeRoomba(wake_pin);

    Note notes[] = {
        {64, 10}, {64, 10}, {0, 10}, {64, 10}, {0, 10}, {60, 10}, {64, 10}, {0, 10}, 
        {67, 10}, {0, 10}, {0, 10}, {0, 10}, {55, 10}, {0, 10}, {0, 10}, {0, 10}
    };

    playStartupDoodle(notes, 16);
}

void Roomba::start() { Serial2.write(START); }

void Roomba::safe()  { Serial2.write(SAFE); }

void Roomba::full()  { Serial2.write(FULL); }

void Roomba::sendDriveCommand(int16_t speed, int16_t turnSpeed) {
    Serial2.write(DRIVE);
    Serial2.write(speed >> 8);
    Serial2.write(speed & 0xFF);
    Serial2.write(turnSpeed >> 8);
    Serial2.write(turnSpeed & 0xFF);
}

void Roomba::sendDockCommand() {
    Serial2.write(DOCK);
}

void Roomba::drive(int speed) {
    speed = clamp(speed, -500, 500);

    sendDriveCommand(speed, 0x8000);
}

void Roomba::turn(int turnSpeed) {
    turnSpeed = clamp(turnSpeed, -1, 1);

    sendDriveCommand(500, turnSpeed);
}

void Roomba::stop() {
    sendDriveCommand(0, 0x8000);
}

void Roomba::playStartupDoodle(Note *notes, uint8_t notes_len) {
    Serial2.write(140); 
    Serial2.write(0);
    Serial2.write(notes_len);
    
    for (int i = 0; i < notes_len; i++) {
        Serial2.write(notes[i].midi_note);
        Serial2.write(notes[i].duration);
    }

    Serial2.write(141); 
    Serial2.write(0); 
}

void Roomba::wakeRoomba(int wake_pin) {
	pinMode(wake_pin, OUTPUT);
	digitalWrite(wake_pin, LOW);
	delay(100);
	digitalWrite(wake_pin, HIGH);
	delay(500);
}