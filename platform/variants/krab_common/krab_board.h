/*
 * KRAB Boards - shared helpers for every KRAB variant.
 *
 * Every KRAB board uses the SAME pin names (A0, D1, MOSI, SDA, TX1 ...).
 * A board that does not have one of those names should mark it with
 * KRAB_PIN_MISSING in its pins_arduino.h, so a sketch that uses it fails to
 * compile with a clear message, for example:
 *
 *     #define A6 KRAB_PIN_MISSING(A6)
 *
 *     error: static assertion failed: KRAB ESP32-C3 has no A6 -- this pin is
 *            not on this board. Look at the pinout in the README.
 *
 * The check only fires when a sketch actually uses the name.
 */
#ifndef KRAB_BOARD_H
#define KRAB_BOARD_H

#ifndef KRAB_BOARD_NAME
#error "pins_arduino.h must #define KRAB_BOARD_NAME before including krab_board.h"
#endif

#ifdef __cplusplus
/* Internal: stops the build with "<board> has no <name> -- <hint>". */
#define KRAB_NOT_ON_BOARD(name, hint)                                    \
  ([]() -> uint8_t {                                                     \
    static_assert(false, KRAB_BOARD_NAME " has no " #name " -- " hint); \
    return 0xFF;                                                         \
  }())
#else
/* C files: an undeclared identifier still gives a readable error. */
#define KRAB_NOT_ON_BOARD(name, hint) KRAB_board_has_no_##name
#endif

/* A pin name that this board does not have. */
#define KRAB_PIN_MISSING(pin) KRAB_NOT_ON_BOARD(pin, "this pin is not on this board. Look at the pinout in the README.")

/* A part (I2C2, SPI2, LED ...) that this board does not have. */
#define KRAB_PART_MISSING(part) KRAB_NOT_ON_BOARD(part, "this part is not on this board.")

#endif /* KRAB_BOARD_H */
