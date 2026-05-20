// Tests _mcpAddr() and _pcaAddr() indirectly: BridgeController passes the
// calculated addresses to the MCP23017 and PCA9685 constructors, which record
// them in mock_mcp::addr and mock_pca::addr.

#include <unity.h>
#include "stubs/Arduino.h"
#include "BridgeController.h"

uint32_t custom_mock_millis = 0;
uint32_t custom_mock_micros = 0;
MockSerial Serial;

using bridge::BridgeController;

static I2CManager bus(8, 9);

void setUp() {
    custom_mock_millis = 0;
    custom_mock_micros = 0;
    mock_mcp::reset();
    mock_pca::reset();
}

void tearDown() {}

// ADDR_BRIDGE_MCP_BASE=0x20, ADDR_BRIDGE_PCA_BASE=0x40, ADDR_BRIDGE_MIN=0x10

void test_bridge1_mcp_address() {
    telemetry::TelemetryManager t("", "");
    BridgeController c(bus, 0x10, &t);
    TEST_ASSERT_EQUAL_HEX8(0x20, mock_mcp::addr);
}

void test_bridge1_pca_address() {
    telemetry::TelemetryManager t("", "");
    BridgeController c(bus, 0x10, &t);
    TEST_ASSERT_EQUAL_HEX8(0x40, mock_pca::addr);
}

void test_bridge2_mcp_address() {
    telemetry::TelemetryManager t("", "");
    BridgeController c(bus, 0x11, &t);
    TEST_ASSERT_EQUAL_HEX8(0x21, mock_mcp::addr);
}

void test_bridge2_pca_address() {
    telemetry::TelemetryManager t("", "");
    BridgeController c(bus, 0x11, &t);
    TEST_ASSERT_EQUAL_HEX8(0x41, mock_pca::addr);
}

void test_bridge3_mcp_address() {
    telemetry::TelemetryManager t("", "");
    BridgeController c(bus, 0x12, &t);
    TEST_ASSERT_EQUAL_HEX8(0x22, mock_mcp::addr);
}

void test_bridge3_pca_address() {
    telemetry::TelemetryManager t("", "");
    BridgeController c(bus, 0x12, &t);
    TEST_ASSERT_EQUAL_HEX8(0x42, mock_pca::addr);
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_bridge1_mcp_address);
    RUN_TEST(test_bridge1_pca_address);
    RUN_TEST(test_bridge2_mcp_address);
    RUN_TEST(test_bridge2_pca_address);
    RUN_TEST(test_bridge3_mcp_address);
    RUN_TEST(test_bridge3_pca_address);
    return UNITY_END();
}
