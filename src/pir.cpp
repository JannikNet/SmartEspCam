#include <pir.h>
#include <driver/gpio.h>
#include <esp_sleep.h>

// Modernes C++: constexpr statt C-Makro, typsicher für ESP-IDF
constexpr gpio_num_t pirPin = GPIO_NUM_3; // gpio3 ist D2 | gpio2 ist D1

void initPir() {
    // Nutzung der ESP-IDF HAL anstelle von pinMode für sauberes Power-Management
    gpio_config_t io_conf = {};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pin_bit_mask = (1ULL << pirPin);
    io_conf.pull_down_en = GPIO_PULLDOWN_ENABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&io_conf);
}

int lesePir() {
    return gpio_get_level(pirPin);
}

void configPirWakeup() {
    // ext0 weckt den ESP32-S3 aus dem Deep Sleep, wenn der Pin HIGH (1) geht
    esp_sleep_enable_ext0_wakeup(pirPin, 1);
}