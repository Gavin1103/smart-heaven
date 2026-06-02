// -----------------------------------------------------------------------------
//  Smart Heaven — Smart City Simulation (smart_city_v2 firmware)
//  File: BridgeSignaling.h — Bridge LEDs (74HC595) signaling
//
//  Author:  Rocco Reus
//  License: MIT — see LICENSE at the repository root.
//  Copyright (c) 2026 Rocco Reus.
// -----------------------------------------------------------------------------
#ifndef BRIDGE_SIGNALING_H
#define BRIDGE_SIGNALING_H

#include "MCP23017.h"
#include "PCA9685.h"
#include <Arduino.h>

namespace bridge {

enum class Color : uint8_t { Off, Red, Green, Yellow };

/// Drives the 74HC595 LED shift register (via MCP23017 Port A/B).
///
/// Shift register is clocked through three MCP23017 pins:
///   SR_DATA  = GPA6   SR_CLK = GPA7   SR_LATCH = GPB0
///
/// LED output map (74HC595 Q0-Q7, J6 on Bridge Node PCB).
/// Remapped 2026-06-02 to match the assembled board: two road signals and two
/// water signals, each a red+green pair (no yellow/status/fault LEDs fitted).
///   Q0 Road Red    Q1 Water Green   Q2 Water Green
///   Q3 Road Green  Q4 Road Green    Q5 Water Red
///   Q6 Water Red   Q7 Road Red
/// Each logical colour drives BOTH of its physical channels.
///
/// (No buzzer: the passive buzzer is not fitted on this board.)
///
/// Call begin() once in setup(). update() is a no-op kept for API symmetry.
class BridgeSignaling {
public:
  BridgeSignaling(MCP23017 &mcp, PCA9685 &pca);

  bool begin();
  void update();

  void setRoadTraffic(Color c);
  void setWaterTraffic(Color c);
  void setStatus(bool s1, bool s2);
  void setFault(bool on);

private:
  MCP23017 &_mcp;
  PCA9685 &_pca;

  // 74HC595 bit masks (Q0 = LSB). Remapped to the assembled PCB wiring: each
  // logical colour drives the PAIR of physical channels carrying it. The road
  // group (Q0,Q3,Q4,Q7) and water group (Q1,Q2,Q5,Q6) are disjoint, so the
  // clear-then-set logic in setRoadTraffic()/setWaterTraffic() never collide.
  static constexpr uint8_t BIT_ROAD_RED = (1u << 0) | (1u << 7);   // both car reds
  static constexpr uint8_t BIT_ROAD_GREEN = (1u << 3) | (1u << 4); // both car greens
  static constexpr uint8_t BIT_ROAD_YELLOW = (1u << 0) | (1u << 7);// no amber LED -> flash red
  static constexpr uint8_t BIT_WATER_RED = (1u << 5) | (1u << 6);  // both boat reds
  static constexpr uint8_t BIT_WATER_GREEN = (1u << 1) | (1u << 2);// both boat greens
  static constexpr uint8_t BIT_STATUS_1 = 0; // not fitted on this board
  static constexpr uint8_t BIT_STATUS_2 = 0; // not fitted on this board
  static constexpr uint8_t BIT_FAULT = 0;    // not fitted on this board

  uint8_t _outputByte = 0x00;

  // Shift 8 bits MSB-first into the 74HC595 via MCP23017 and latch.
  // Mirrors write_byte() from shift_register.rs -- same bit order.
  void _writeByte(uint8_t data);
  void _flushOutputs();
};

} // namespace bridge

#endif // BRIDGE_SIGNALING_H
