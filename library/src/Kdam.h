/*
 * Kdam.h - easy names for KDAM development boards.
 *
 *   #include <Kdam.h>
 *
 *   I2C1.begin();                     // I2C on the SDA / SCL pins
 *   SPI1.begin();                     // SPI on MOSI / SCLK / MISO / CS
 *   UART1.begin(115200);              // serial port on TX1 / RX1
 *   I2C2.begin(sda, scl);             // a second I2C on pins you choose
 *   SPI2.begin(sclk, miso, mosi, cs); // a second SPI on pins you choose
 *   Kdam.led(true);                   // built-in LED on / off
 *
 * These are just other names for the normal Arduino objects:
 *   I2C1 = Wire, I2C2 = Wire1, SPI1 = SPI, UART1 = Serial1,
 *   SPI2 = a second SPIClass on the chip's other SPI bus.
 * So every Arduino library that uses Wire / SPI / Serial1 still works.
 *
 * The pin numbers come from the board you pick in Tools > Board, so the same
 * sketch works on every KDAM board that has the same names. If the board does
 * not have something your sketch uses, you get a clear compile error.
 */
#ifndef KDAM_H
#define KDAM_H

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>

#ifndef KDAM_BOARD_NAME
#error "The Kdam library needs a KDAM board. Pick one in Tools > Board > KDAM Development."
#endif

/* ESP-IDF already uses the names UART1 and I2C1 for its hardware registers.
 * Load those headers now, before our names below, so they never collide. */
#if __has_include(<soc/uart_struct.h>)
#include <soc/uart_struct.h>
#endif
#if __has_include(<soc/i2c_struct.h>)
#include <soc/i2c_struct.h>
#endif

/* Does this chip have a second I2C / a second free SPI bus? */
#if defined(SOC_I2C_NUM) && (SOC_I2C_NUM > 1)
#define KDAM_HAS_I2C2 1
#elif defined(SOC_HP_I2C_NUM) && (SOC_HP_I2C_NUM > 1)
#define KDAM_HAS_I2C2 1
#else
#define KDAM_HAS_I2C2 0
#endif

#if defined(SOC_SPI_PERIPH_NUM) && (SOC_SPI_PERIPH_NUM > 2)
#define KDAM_HAS_SPI2 1
#else
#define KDAM_HAS_SPI2 0
#endif

/* The objects live in namespace "kdam" so they never clash with ESP-IDF's
 * own linker symbols. The macros at the end give them their short names. */
namespace kdam {

inline TwoWire &I2C1 = Wire;          // SDA / SCL
inline SPIClass &SPI1 = SPI;          // MOSI / SCLK / MISO / CS
inline HardwareSerial &UART1 = Serial1;  // TX1 / RX1

#if KDAM_HAS_I2C2
inline TwoWire &I2C2 = Wire1;  // pins chosen in I2C2.begin(sda, scl)
#endif

#if KDAM_HAS_SPI2
extern SPIClass SPI2;  // pins chosen in SPI2.begin(sclk, miso, mosi, cs)
#endif

class Board {
public:
  /* Name of the selected board, e.g. "KDAM ESP32-S3". */
  const char *name() const {
    return KDAM_BOARD_NAME;
  }

#ifdef KDAM_LED_ON
  /* Turn the built-in LED on (true) or off (false). */
  void led(bool on);
  /* Flip the built-in LED. */
  void ledToggle();
  /* Is the built-in LED on right now? */
  bool ledIsOn() const {
    return _ledOn;
  }
#else
  template<typename T = void> void led(bool) {
    static_assert(sizeof(T) == 0, KDAM_BOARD_NAME " has no LED -- this part is not on this board.");
  }
  template<typename T = void> void ledToggle() {
    static_assert(sizeof(T) == 0, KDAM_BOARD_NAME " has no LED -- this part is not on this board.");
  }
#endif

private:
  bool _ledReady = false;
  bool _ledOn = false;
};

}  // namespace kdam

extern kdam::Board Kdam;

/* Short names */
#define I2C1  kdam::I2C1
#define SPI1  kdam::SPI1
#define UART1 kdam::UART1

#if KDAM_HAS_I2C2
#define I2C2 kdam::I2C2
#else
#define I2C2 KDAM_PART_MISSING(I2C2)
#endif

#if KDAM_HAS_SPI2
#define SPI2 kdam::SPI2
#else
#define SPI2 KDAM_PART_MISSING(SPI2)
#endif

#endif /* KDAM_H */
