#pragma once

// ── WiFi Credentials ─────────────────────────────────────────────────────────
// Override at build time via platformio.ini build_flags:
//   build_flags = -DTELEMETRY_WIFI_SSID='"MyNetwork"'
//                 -DTELEMETRY_WIFI_PASSWORD='"MyPassword"'
#ifndef TELEMETRY_WIFI_SSID
#define TELEMETRY_WIFI_SSID      "YOUR_WIFI_SSID"
#endif

#ifndef TELEMETRY_WIFI_PASSWORD
#define TELEMETRY_WIFI_PASSWORD  "YOUR_WIFI_PASSWORD"
#endif

// The same firmware image flashes to two boards on the same SSID but with
// DIFFERENT passwords (bridge board vs railway board). main.cpp picks the right
// one at boot by probing I2C for the bridge PCB. Both default to the single
// TELEMETRY_WIFI_PASSWORD above so non-dual builds keep working.
#ifndef TELEMETRY_WIFI_PASSWORD_BRIDGE
#define TELEMETRY_WIFI_PASSWORD_BRIDGE   TELEMETRY_WIFI_PASSWORD
#endif

#ifndef TELEMETRY_WIFI_PASSWORD_RAILWAY
#define TELEMETRY_WIFI_PASSWORD_RAILWAY  TELEMETRY_WIFI_PASSWORD
#endif

// ── Device Identity ───────────────────────────────────────────────────────────
// Default deviceCode for the shared TelemetryManager (used by payloads that
// don't set their own). Per-device nodes can override per-payload — see the
// railway node, which reports as TELEMETRY_RAIL_DEVICE_ID.
#ifndef TELEMETRY_DEVICE_ID
#define TELEMETRY_DEVICE_ID      "bridge-01"
#endif

#ifndef TELEMETRY_RAIL_DEVICE_ID
#define TELEMETRY_RAIL_DEVICE_ID "railway-01"
#endif

// ── Backend Endpoint ─────────────────────────────────────────────────────────
// POST <endpoint>  →  expects 2xx on success
#ifndef TELEMETRY_ENDPOINT
#define TELEMETRY_ENDPOINT       "https://smart-heaven-api.gavintjin.nl/telemetry"
#endif

// ── API Key ───────────────────────────────────────────────────────────────────
// Sent as X-Api-Key header on every POST. Override via build_flags if needed.
#ifndef TELEMETRY_API_KEY
#define TELEMETRY_API_KEY  "bridge-01.871993c084f854d14f86155d06aa23881df4e6873e3013b6f90094956ac54a3d"
#endif

// ── Connection Timeouts ───────────────────────────────────────────────────────
#define TELEMETRY_HTTP_TIMEOUT_MS   5000U
#define TELEMETRY_WIFI_TIMEOUT_MS  10000U
