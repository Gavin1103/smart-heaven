// -----------------------------------------------------------------------------
//  Smart Heaven — Smart City Simulation (smart_city_v2 firmware)
//  File: MCP23017.h — MCP23017 I2C GPIO-expander driver
//
//  Author:  Rocco Reus
//  License: MIT — see LICENSE at the repository root.
//  Copyright (c) 2026 Rocco Reus.
// -----------------------------------------------------------------------------
#pragma once

#include "I2CManager.h"
#include <Arduino.h>

/// Thin driver for MCP23017 I/O expander using I2CManager for bus access.
/// IOCON.BANK=0 (default register map).
class MCP23017 {
public:
  MCP23017(I2CManager &bus, uint8_t addr);

  /// Configure direction (1=input, 0=output) and pull-ups for both ports.
  bool begin(uint8_t iodirA, uint8_t iodirB, uint8_t gppuA, uint8_t gppuB);

  uint8_t readPortA();
  uint8_t readPortB();

  /// Write output latch A (only affects output-configured pins).
  void writePortA(uint8_t val);

  /// Set or clear a single bit in the output latch for Port A, then write.
  void setBitA(uint8_t bit, bool on);

  /// Set or clear a single bit in the output latch for Port B, then write.
  void setBitB(uint8_t bit, bool on);

  /// Pulse a Port A output bit HIGH then LOW within a SINGLE I2C transaction
  /// (relies on IOCON.SEQOP=1 byte mode, set in begin()). At 400 kHz the HIGH
  /// phase is ~one byte (~22 us) — short enough to clock the HX711 without
  /// tripping its 60 us PD_SCK power-down. The bit ends LOW; other bits kept.
  void pulseBitA(uint8_t bit);

  /// Forward a runtime bus-clock change to the shared I2CManager.
  void setBusClock(uint32_t hz);

  /// Cached output latch value for Port A (used by BridgeMotion to preserve
  /// upper nibble).
  uint8_t latchA() const { return _latchA; }

private:
  I2CManager &_bus;
  uint8_t _addr;
  uint8_t _latchA = 0;
  uint8_t _latchB = 0;

  // Last successfully read input bytes. Returned when an I2C read fails so a
  // transient bus error cannot inject a spurious all-low (= all active-low
  // inputs triggered) reading into the FSM. Seeded 0xFF = nothing triggered.
  uint8_t _lastInputA = 0xFF;
  uint8_t _lastInputB = 0xFF;

  // MCP23017 register addresses (IOCON.BANK=0)
  static constexpr uint8_t REG_IODIRA = 0x00;
  static constexpr uint8_t REG_IODIRB = 0x01;
  static constexpr uint8_t REG_IOCON = 0x0A;
  static constexpr uint8_t REG_GPPUA = 0x0C;
  static constexpr uint8_t REG_GPPUB = 0x0D;
  static constexpr uint8_t REG_GPIOA = 0x12;
  static constexpr uint8_t REG_GPIOB = 0x13;
  static constexpr uint8_t REG_OLATA = 0x14;
  static constexpr uint8_t REG_OLATB = 0x15;
};
