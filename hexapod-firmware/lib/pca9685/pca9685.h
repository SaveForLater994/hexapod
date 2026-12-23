#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "driver/i2c_master.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PCA9685_DEFAULT_ADDRESS   0x40
#define PCA9685_DEFAULT_FREQ_HZ   50
#define PCA9685_DEFAULT_I2C_HZ    100000

typedef struct pca9685_dev_t *pca9685_handle_t;

typedef struct {
    uint8_t address;
    uint32_t scl_speed_hz;
} pca9685_info_t;

typedef struct {
    uint16_t pwm_freq_hz;
} pca9685_config_t;

#define PCA9685_DEFAULT_INFO() \
    (pca9685_info_t){ \
        .address = PCA9685_DEFAULT_ADDRESS, \
        .scl_speed_hz = PCA9685_DEFAULT_I2C_HZ, \
    }

#define PCA9685_DEFAULT_CONFIG() \
    (pca9685_config_t){ \
        .pwm_freq_hz = PCA9685_DEFAULT_FREQ_HZ, \
    }

esp_err_t pca9685_create(i2c_master_bus_handle_t bus_handle, pca9685_info_t info, pca9685_handle_t *out_handle);
esp_err_t pca9685_config(pca9685_handle_t handle, pca9685_config_t config);
esp_err_t pca9685_set_pwm(pca9685_handle_t handle, uint8_t channel, uint16_t off_val);
esp_err_t pca9685_delete(pca9685_handle_t handle);

#ifdef __cplusplus
}
#endif
