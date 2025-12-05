/*
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

#include <esp_err.h>
#include <esp_log.h>
#include <driver/gpio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/timers.h>
#include <lib/support/CodeUtils.h>

#include <drivers/pir.h>

#define PIR_SENSOR_PIN (static_cast<gpio_num_t>(CONFIG_PIR_DATA_PIN))
#define DEBOUNCE_TIME_MS 50  // Debounce time in milliseconds

static const char *TAG = "pir_sensor";

typedef struct {
    pir_sensor_config_t *config;
    bool is_initialized;
    bool motion_detected;
    TimerHandle_t debounce_timer;
} pir_sensor_ctx_t;

static pir_sensor_ctx_t s_ctx = {0};

static void debounce_timer_callback(TimerHandle_t xTimer)
{
    // Read the current GPIO state after debounce period
    int gpio_level = gpio_get_level(PIR_SENSOR_PIN);

    // Invert the logic: motion detected when GPIO is LOW (0)
    bool new_motion_state = (gpio_level == 0);

    // Only notify if motion state actually changed
    if (s_ctx.motion_detected != new_motion_state) {
        s_ctx.motion_detected = new_motion_state;
        ESP_LOGI(TAG, "Motion state: %s", s_ctx.motion_detected ? "DETECTED" : "CLEAR");

        if (s_ctx.config && s_ctx.config->cb) {
            s_ctx.config->cb(s_ctx.config->endpoint_id, s_ctx.motion_detected, s_ctx.config->user_data);
        }
    }
}

static void IRAM_ATTR pir_gpio_handler(void *arg)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    // Reset the debounce timer from ISR
    if (s_ctx.debounce_timer != NULL) {
        xTimerResetFromISR(s_ctx.debounce_timer, &xHigherPriorityTaskWoken);
    }

    if (xHigherPriorityTaskWoken == pdTRUE) {
        portYIELD_FROM_ISR();
    }
}

static void pir_gpio_init(gpio_num_t pin)
{
    gpio_reset_pin(pin);
    gpio_set_intr_type(pin, GPIO_INTR_ANYEDGE);
    gpio_set_direction(pin, GPIO_MODE_INPUT);

    // Use pull-up since BTE16-19 outputs HIGH when no motion
    gpio_set_pull_mode(pin, GPIO_PULLUP_ONLY);

    gpio_install_isr_service(0);
    gpio_isr_handler_add(pin, pir_gpio_handler, NULL);

    ESP_LOGI(TAG, "PIR sensor initialized on GPIO %d", pin);
}

esp_err_t pir_sensor_init(pir_sensor_config_t *config)
{
    if (config == NULL) {
        ESP_LOGE(TAG, "Config is NULL");
        return ESP_ERR_INVALID_ARG;
    }
    if (s_ctx.is_initialized) {
        ESP_LOGE(TAG, "Already initialized");
        return ESP_ERR_INVALID_STATE;
    }

    s_ctx.config = config;
    s_ctx.motion_detected = false;

    // Create debounce timer
    s_ctx.debounce_timer = xTimerCreate(
        "pir_debounce",
        pdMS_TO_TICKS(DEBOUNCE_TIME_MS),
        pdFALSE,  // One-shot timer
        NULL,
        debounce_timer_callback
    );

    if (s_ctx.debounce_timer == NULL) {
        ESP_LOGE(TAG, "Failed to create debounce timer");
        return ESP_ERR_NO_MEM;
    }

    pir_gpio_init(PIR_SENSOR_PIN);

    s_ctx.is_initialized = true;

    return ESP_OK;
}
