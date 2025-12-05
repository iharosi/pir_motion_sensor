/*
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

// This file implements the PIR motion sensor driver for BTE16-19 module.
// BTE16-19 behavior: OUT pin has voltage when NO motion, cuts voltage when motion detected.
#pragma once

#include <esp_err.h>

using pir_sensor_cb_t = void (*)(uint16_t endpoint_id, bool motion_detected, void *user_data);

typedef struct {
    // This callback function will be called when motion state changes
    pir_sensor_cb_t cb = NULL;
    // endpoint_id associated with occupancy sensor
    uint16_t endpoint_id;
    // user data
    void *user_data = NULL;
} pir_sensor_config_t;

/**
 * @brief Initialize PIR sensor driver. This function should be called only once
 *
 * @param config sensor configurations. This should last for the lifetime of the driver
 *               as driver layer do not make a copy of this object.
 *
 * @return esp_err_t - ESP_OK on success,
 *                     ESP_ERR_INVALID_ARG if config is NULL
 *                     ESP_ERR_INVALID_STATE if driver is already initialized
 *                     appropriate error code otherwise
 */
esp_err_t pir_sensor_init(pir_sensor_config_t *config);
