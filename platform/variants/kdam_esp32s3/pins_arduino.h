/*
 * KDAM ESP32-S3 - pin map
 * Module: ESP32-S3-WROOM-1 N16R8 (16MB QIO flash, 8MB octal PSRAM)
 *
 * Use the names printed on the board. You never need GPIO numbers.
 *
 *   Analog   A0..A7      (all ADC1, so they work while Wi-Fi is on)
 *   Digital  D1..D10
 *   SPI1     MOSI SCLK MISO CS
 *   I2C1     SDA SCL
 *   UART0    TX0 RX0
 *   UART1    TX1 RX1
 *   LED      on D8, active HIGH (plain LED, not RGB)
 *   BOOT     button on GPIO0, RESET is the EN pin
 *
 * Not exposed (used inside the module / board):
 *   GPIO19, GPIO20  native USB D- / D+
 *   GPIO35..37      octal PSRAM
 *   GPIO45, GPIO46  strapping pins, not connected
 */
#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>
#include "soc/soc_caps.h"

/* ---- Board identity --------------------------------------------------- */
#define KDAM_BOARD_NAME "KDAM ESP32-S3"
#define KDAM_ESP32S3 1
#include "../kdam_common/kdam_board.h"

/* Espressif's default native-USB IDs (USB Serial/JTAG) */
#define USB_VID          0x303a
#define USB_PID          0x1001
#define USB_MANUFACTURER "KDAM"
#define USB_PRODUCT      "KDAM ESP32-S3"

/* ---- Built-in LED ----------------------------------------------------- */
/* A plain LED on GPIO48. RGB_BUILTIN is intentionally NOT defined, so
 * digitalWrite(LED_BUILTIN, HIGH) drives the pin directly. */
static const uint8_t LED_BUILTIN = 48;
#define BUILTIN_LED  LED_BUILTIN /* backward compatibility */
#define LED_BUILTIN  LED_BUILTIN /* allow #ifdef LED_BUILTIN */
#define KDAM_LED_ON  HIGH
#define KDAM_LED_OFF LOW

static const uint8_t BOOT_BUTTON = 0; /* reads LOW when pressed */

/* ---- Analog (ADC1) ---------------------------------------------------- */
static const uint8_t A0 = 1;
static const uint8_t A1 = 2;
static const uint8_t A2 = 3;
static const uint8_t A3 = 4;
static const uint8_t A4 = 5;
static const uint8_t A5 = 6;
static const uint8_t A6 = 7;
static const uint8_t A7 = 8;

/* ---- Digital ---------------------------------------------------------- */
#define D0 KDAM_PIN_MISSING(D0) /* KDAM digital pins start at D1 */
static const uint8_t D1 = 21;
static const uint8_t D2 = 38;
static const uint8_t D3 = 39;
static const uint8_t D4 = 40;
static const uint8_t D5 = 41;
static const uint8_t D6 = 42;
static const uint8_t D7 = 47;
static const uint8_t D8 = 48; /* also the built-in LED */
static const uint8_t D9 = 9;
static const uint8_t D10 = 10;

/* ---- SPI1 (board names + standard Arduino names) ---------------------- */
static const uint8_t MOSI = 11;
static const uint8_t SCLK = 12;
static const uint8_t MISO = 13;
static const uint8_t CS = 14;
static const uint8_t SCK = SCLK; /* standard Arduino name */
static const uint8_t SS = CS;    /* standard Arduino name */

/* ---- I2C1 ------------------------------------------------------------- */
static const uint8_t SDA = 15;
static const uint8_t SCL = 16;

/* ---- UART0 (Serial0) -------------------------------------------------- */
static const uint8_t TX0 = 43;
static const uint8_t RX0 = 44;
static const uint8_t TX = TX0; /* standard Arduino name */
static const uint8_t RX = RX0; /* standard Arduino name */

/* ---- UART1 (Serial1) -------------------------------------------------- */
/* Macros, because the esp32 core reads TX1/RX1 to pick Serial1's default
 * pins (Serial1.begin(115200) uses them automatically). */
#define TX1 17
#define RX1 18

#endif /* Pins_Arduino_h */
