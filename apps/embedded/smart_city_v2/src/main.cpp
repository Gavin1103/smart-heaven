#include <Arduino.h>
#include "I2CManager.h"
#include "city_config.h"
#include "BridgeController.h" 

// Single shared I2C manager
static I2CManager i2c(I2C_SDA_PIN, I2C_SCL_PIN, 400000);

// Added "bridge::" namespace prefix
bridge::BridgeController bridgeNode(i2c, 0x10);

void bridgeTask(void *pvParameters) {
    bridgeNode.begin();
    for(;;) {
        bridgeNode.update();
        vTaskDelay(pdMS_TO_TICKS(10)); // 100Hz logic rate
    }
}

void setup() {
    Serial.begin(115200);
    i2c.begin();

    // Launch bridge logic as a separate thread
    xTaskCreate(bridgeTask, "BridgeTask", 4096, NULL, 1, NULL);
}

void loop() {
    vTaskDelay(pdMS_TO_TICKS(1000));
}