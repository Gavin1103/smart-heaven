#pragma once

// ── WiFi Credentials ─────────────────────────────────────────────────────────
// Override at build time via platformio.ini build_flags:
//   build_flags = -DTRAFFIC_WIFI_SSID='"MyNetwork"'
//                 -DTRAFFIC_WIFI_PASSWORD='"MyPassword"'
#ifndef TRAFFIC_WIFI_SSID
#define TRAFFIC_WIFI_SSID      "YOUR_WIFI_SSID"
#endif

#ifndef TRAFFIC_WIFI_PASSWORD
#define TRAFFIC_WIFI_PASSWORD  "YOUR_WIFI_PASSWORD"
#endif

// ── Device Identity ───────────────────────────────────────────────────────────
// deviceCode must match the 'code' field of the Device record in the database.
// API key format: "<deviceCode>.<secret>"
#ifndef TRAFFIC_DEVICE_CODE
#define TRAFFIC_DEVICE_CODE    "traffic-01"
#endif

#ifndef TRAFFIC_API_KEY
#define TRAFFIC_API_KEY        "traffic-01.YOUR_SECRET_HERE"
#endif

// ── Backend Endpoints ─────────────────────────────────────────────────────────
#ifndef TRAFFIC_TELEMETRY_ENDPOINT
#define TRAFFIC_TELEMETRY_ENDPOINT \
    "https://smart-heaven-api.gavintjin.nl/api/v1/telemetry"
#endif

// ── Timeouts ──────────────────────────────────────────────────────────────────
#define TRAFFIC_HTTP_TIMEOUT_MS  5000U
#define TRAFFIC_WIFI_TIMEOUT_MS  10000U
