// -----------------------------------------------------------------------------
//  Smart Heaven — Smart City Simulation (smart_city_v2 firmware)
//  File: main.cpp — Production entry point; wires CityModules into FreeRTOS tasks
//
//  Author:  Rocco Reus
//  License: MIT — see LICENSE at the repository root.
//  Copyright (c) 2026 Rocco Reus.
// -----------------------------------------------------------------------------
#include <Arduino.h>
#include <WiFi.h>
#include "I2CManager.h"
#include "city_config.h"
#include "telemetry_config.h"
#include "TelemetryManager.h"
#include "BridgeController.h"
#include "RailwayController.h"

// Single shared I2C manager
static I2CManager i2c(I2C_SDA_PIN, I2C_SCL_PIN, 100000);

// Remote telemetry — POST JSON events to the backend over WiFi
static telemetry::TelemetryManager gTelemetry(TELEMETRY_ENDPOINT, TELEMETRY_DEVICE_ID);

// Bridge state machine wired to telemetry so every state change is reported
bridge::BridgeController bridgeNode(i2c, 0x10, &gTelemetry);

// Railway crossing — direct-GPIO module (no I2C bus needed), same telemetry
// sink but reports under its own deviceCode (railway-01).
railway::RailwayController railwayNode(0x40, &gTelemetry, TELEMETRY_RAIL_DEVICE_ID);

void bridgeTask(void *pvParameters) {
    if (!bridgeNode.begin()) {
        // PCB not responding (MCP23017 / PCA9685 missing or mis-addressed).
        // Running update() over a dead bus would drive a blind control loop,
        // so halt here instead and let the error log stand.
        Serial.println("[Bridge] FATAL: begin() failed — bridge task halted");
        for (;;) {
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
    for(;;) {
        bridgeNode.update();
        vTaskDelay(pdMS_TO_TICKS(1)); // 1 kHz — needed for HC-SR04 echo edge detection
    }
}

void railwayTask(void *pvParameters) {
    railwayNode.begin();
    for (;;) {
        railwayNode.update();
        vTaskDelay(pdMS_TO_TICKS(10)); // 100 Hz logic rate
    }
}

// The bridge and railway boards run this identical image but join the same SSID
// with different passwords. The bridge board is the only one carrying the PCB's
// MCP23017 (ADDR_BRIDGE_MCP_BASE = 0x20), so a positive I2C probe there means
// "bridge board"; anything else is the railway board. Call after i2c.begin().
static const char* selectWiFiPassword() {
    for (uint8_t addr : i2c.scan()) {
        if (addr == ADDR_BRIDGE_MCP_BASE) {
            Serial.println("[WiFi] Bridge PCB detected (MCP23017 @ 0x20) — bridge board");
            return TELEMETRY_WIFI_PASSWORD_BRIDGE;
        }
    }
    Serial.println("[WiFi] No bridge PCB on I2C — railway board");
    return TELEMETRY_WIFI_PASSWORD_RAILWAY;
}

static void connectWiFi() {
    Serial.printf("[WiFi] MAC: %s\n", WiFi.macAddress().c_str());
    Serial.printf("[WiFi] Connecting to \"%s\"\n", TELEMETRY_WIFI_SSID);
    // Reconnect automatically if the link drops later — otherwise telemetry is
    // lost permanently after the first disconnect.
    WiFi.setAutoReconnect(true);
    WiFi.begin(TELEMETRY_WIFI_SSID, selectWiFiPassword());

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED &&
           millis() - start < TELEMETRY_WIFI_TIMEOUT_MS) {
        vTaskDelay(pdMS_TO_TICKS(500));
        Serial.print(".");
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
        Serial.printf("[WiFi] Connected — IP: %s\n",
                      WiFi.localIP().toString().c_str());
    } else {
        Serial.println("[WiFi] WARN: connection failed — telemetry will be offline");
    }
}

void setup() {
    Serial.begin(115200);
    i2c.begin();

    connectWiFi();
    gTelemetry.begin();

    // Launch bridge logic as a separate thread
    xTaskCreate(bridgeTask, "BridgeTask", 4096, NULL, 1, NULL);

    // Launch railway crossing logic as its own thread
    xTaskCreate(railwayTask, "RailwayTask", 4096, NULL, 1, NULL);
}

void loop() {
    vTaskDelay(pdMS_TO_TICKS(1000));
}
