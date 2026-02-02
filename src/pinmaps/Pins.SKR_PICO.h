// -------------------------------------------------------------------------------------------------
// Pinmap for the BTT SKR Pico Version 1.0 (RP2040)
#pragma once

#if defined(ARDUINO_ARCH_RP2040)

#ifndef Pins_BTT_SKR_Pico_h
#define Pins_BTT_SKR_Pico_h
#endif

// Serial Ports
// USB Serial is 'Serial'
#if SERIAL_A_BAUD_DEFAULT != OFF
  #define SERIAL_A              Serial
#endif

// UART0 (GPIO 0/1) - Header "UART1" on board?
// UART1 (GPIO 4/5)? No.
// Let's use the dedicatd UART pins if available or map to headers
// SKR Pico has "UART" connector: TX=GPIO0, RX=GPIO1
#if SERIAL_B_BAUD_DEFAULT != OFF
  #define SERIAL_B              Serial1
  #define SERIAL_B_RX           1
  #define SERIAL_B_TX           0
#endif

// --- RA/Azimuth Achse (X-Port) ---
#define AXIS1_STEP_PIN      11
#define AXIS1_DIR_PIN       10
#define AXIS1_ENABLE_PIN    12  // Korrigiert laut Bild: IO12

// --- DEC/Altitude Achse (Y-Port) ---
#define AXIS2_STEP_PIN      6
#define AXIS2_DIR_PIN       5
#define AXIS2_ENABLE_PIN    7   // Laut Bild: IO7

// --- TMC2209 UART Konfiguration ---
// Using Hardware Serial (Serial2) on pins 8 and 9
#define DRIVER_TMC_STEPPER   // Enable StepperUART driver (supports HardwareSerial)
#define SERIAL_TMC           HardSerial
#define SERIAL_TMC_HARDWARE_UART
#define SERIAL_TMC_RX        9  // Laut Bild: IO9
#define SERIAL_TMC_TX        8  // Laut Bild: IO8

//#define DRIVER_TMC_STEPPER 
// Use SoftwareSerial workaround
//#define SERIAL_TMC SoftSerial
//#define AXIS1_M2_PIN 8 // TX
//#define AXIS1_M3_PIN 9 // RX
//#define AXIS2_M2_PIN 8 // TX
//#define AXIS2_M3_PIN 9 // RX
#define SERIAL_TMC_BAUD 115200 // Default baud rate

#define SERIAL_TMC_ADDRESS_MAP(x) ((x) == 0 ? 0 : 2) // Map Axis1(0)->X(0) and Axis2(1)->Y(2)

// --- Optionale Z- und E-Ports (falls du sie für Fokus oder Rotator brauchst) ---
// Z-Port: STEP 19, DIR 28, EN 2
// E-Port: STEP 14, DIR 13, EN 15


#else
  #error "Wrong processor for this configuration!"
#endif
