#include <Arduino.h>
#include "I2CManager.h"
#include "city_config.h"

// Single shared I2C manager – injected into every tile component
static I2CManager i2c(I2C_SDA_PIN, I2C_SCL_PIN, 400000);

void setup()
{
    Serial.begin(115200);
    vTaskDelay(pdMS_TO_TICKS(500));  // let serial settle

    if (!i2c.begin()) {
        Serial.println("[main] I2C init failed – halting");
        while (true) { vTaskDelay(pdMS_TO_TICKS(1000)); }
    }

    // Discover which tile modules are present
    auto devices = i2c.scan();
    Serial.printf("[main] Found %u I2C device(s)\n", (unsigned)devices.size());

    // TODO: instantiate Bridge / TrafficLight / Parking classes here,
    //       passing i2c by reference so they share the mutex-protected bus.
}

void loop()
{
    // All tile logic runs in FreeRTOS tasks; nothing needed here.
    vTaskDelay(pdMS_TO_TICKS(1000));
}
