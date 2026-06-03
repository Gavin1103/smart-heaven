// -----------------------------------------------------------------------------
//  Smart Heaven — Smart City Simulation (smart_city_v2 firmware)
//  File: CityModule.h — Shared city-module interface (begin/update/getName)
//
//  Author:  Rocco Reus
//  License: MIT — see LICENSE at the repository root.
//  Copyright (c) 2026 Rocco Reus.
// -----------------------------------------------------------------------------
#ifndef CITY_MODULE_H
#define CITY_MODULE_H

#include <Arduino.h>

class CityModule {
public:
  virtual ~CityModule() {}
  virtual bool begin() = 0;
  virtual void update() = 0;
  virtual const char *getName() = 0;
};

#endif