// -----------------------------------------------------------------------------
//  Smart Heaven — Smart City Simulation (smart_city_v2 firmware)
//  File: I2CManager.h — Mutex-protected shared I2C bus wrapper
//
//  Author:  Rocco Reus
//  License: MIT — see LICENSE at the repository root.
//  Copyright (c) 2026 Rocco Reus.
// -----------------------------------------------------------------------------
#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <vector>

// Timeout for acquiring the I2C mutex (ms → ticks)
static constexpr uint32_t I2C_MUTEX_TIMEOUT_MS = 100;

// A register read is retried this many times on a transient bus error (timeout /
// short read) before giving up. The shared bus picks up switching noise from the
// stepper coils and servos; a quick retry recovers the read without dropping data.
static constexpr uint8_t I2C_READ_RETRIES = 3;

class I2CManager {
public:
    /**
     * @param sda     GPIO pin for SDA
     * @param scl     GPIO pin for SCL
     * @param freq    I2C clock frequency in Hz (default 100 kHz — standard mode,
     *                chosen for noise tolerance on the shared stepper/servo bus)
     */
    I2CManager(uint8_t sda, uint8_t scl, uint32_t freq = 100000);

    // No copy – owns a FreeRTOS mutex handle
    I2CManager(const I2CManager&)            = delete;
    I2CManager& operator=(const I2CManager&) = delete;

    ~I2CManager();

    /**
     * Initialises Wire and creates the mutex.
     * Call once from setup() before any tile logic starts.
     * @return true on success
     */
    bool begin();

    /**
     * Change the bus clock at runtime. Used to briefly bump to 400 kHz for the
     * HX711 read burst (so each bit-banged clock pulse is < 60 µs and the chip
     * doesn't power down), then drop back to the noise-tolerant 100 kHz.
     */
    void setBusClock(uint32_t hz);

    /**
     * Scans the full 7-bit address space and returns every responding address.
     * Safe to call from any task.
     */
    std::vector<uint8_t> scan();

    /**
     * Write bytes to a register on a device.
     *
     * @param addr   7-bit I2C address
     * @param reg    Register / sub-address byte
     * @param data   Pointer to data buffer
     * @param len    Number of bytes to write
     * @return true if the transmission was acknowledged
     */
    bool writeBytes(uint8_t addr, uint8_t reg, const uint8_t* data, size_t len);

    /**
     * Read bytes from a register on a device.
     *
     * @param addr   7-bit I2C address
     * @param reg    Register / sub-address byte
     * @param buf    Output buffer (must be at least `len` bytes)
     * @param len    Number of bytes to read
     * @return true if all bytes were received
     */
    bool readBytes(uint8_t addr, uint8_t reg, uint8_t* buf, size_t len);

private:
    uint8_t  sda_;
    uint8_t  scl_;
    uint32_t freq_;

    SemaphoreHandle_t mutex_;

    /** Acquire mutex with timeout. Returns false if it could not be taken. */
    bool takeMutex();

    /** Release mutex – only call after a successful takeMutex(). */
    void giveMutex();
};
