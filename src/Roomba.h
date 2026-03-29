#pragma once
#include <Arduino.h>
#include "Note.h"

enum RoombaOpcode {
	DRIVE = 137,
	START = 128,
	SAFE = 131,
	FULL = 132,
	DOCK = 143
};

class Roomba {
private:
	int wake_pin;

public:
	Roomba(int rx_pin, int tx_pin, int wake_pin);

	void start();
	void safe();
	void full();

	void sendDriveCommand(int16_t speed, int16_t turnSpeed);
	void sendDockCommand();

    void drive(int speed);
	void turn(int turnSpeed);
	void stop();

	void playStartupDoodle(Note *notes, uint8_t notes_len);
	void wakeRoomba(int wake_pin);
};