
#pragma once

//import libarries
#include <MD_MAX72xx.h>
#include <MD_Parola.h>
#include <SPI.h>

//create and setup display using default SPI interface
//DIN to 11; CLK to 13; CS to 3;
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4
#define CS_PIN 3
#define SCREEN_WIDTH 32
#define SCREEN_HEIGHT 8

MD_MAX72XX ds = MD_MAX72XX(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);
MD_Parola text_ds = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

//setup joystick analog pins
//VRX to A0; VRY to A1; SW to A2;
#define VRX_PIN A0
#define VRY_PIN A1
#define BUTTON_PIN A2
#define HIGH_THRESHOLD 400
#define LOW_THRESHOLD 100

//animation speeds
#define LOSE_SPEED 3500
#define TITLE_SPEED 2800
#define WIN_SPEED 4000

//speaker on pin 9
#define SPEAKER_PIN 9

bool game = false;
bool playing = true;
