#include "pca9685.h"
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define PCA9685_REG_MODE1       0x00
#define PCA9685_REG_MODE2       0x01
#define PCA9685_REG_LED0_ON_L   0x06
#define PCA9685_REG_PRESCALE    0xFE

#define PCA9685_MODE1_RESTART   0x80
#define PCA9685_MODE1_AI        0x20
#define PCA9685_MODE1_SLEEP     0x10
#define PCA9685_MODE2_OUTDRV    0x04

#define PCA9685_OSC_CLOCK_HZ    25000000.0f
#define PCA9685_I2C_TIMEOUT_MS  100

struct pca9685_dev_t {
    i2c_master_dev_handle_t i2c_dev;
    uint8_t address;
};

static esp_err_t pca9685_write_reg(pca9685_handle_t handle, uint8_t reg, uint8_t val)
{
    uint8_t data[2] = { reg, val };
    return i2c_master_transmit(handle->i2c_dev, data, sizeof(data), PCA9685_I2C_TIMEOUT_MS);
}

static esp_err_t pca9685_read_reg(pca9685_handle_t handle, uint8_t reg, uint8_t *val)
{
    return i2c_master_transmit_receive(handle->i2c_dev, &reg, 1, val, 1, PCA9685_I2C_TIMEOUT_MS);
}

esp_err_t pca9685_create(i2c_master_bus_handle_t bus_handle, pca9685_info_t info, pca9685_handle_t *out_handle)
{
    if (bus_handle == NULL || out_handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    pca9685_handle_t dev = calloc(1, sizeof(struct pca9685_dev_t));
    if (dev == NULL) {
        return ESP_ERR_NO_MEM;
    }

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = info.address,
        .scl_speed_hz = info.scl_speed_hz ? info.scl_speed_hz : PCA9685_DEFAULT_I2C_HZ,
    };

    esp_err_t err = i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev->i2c_dev);
    if (err != ESP_OK) {
        free(dev);
        return err;
    }

    dev->address = info.address;
    *out_handle = dev;
    return ESP_OK;
}

esp_err_t pca9685_config(pca9685_handle_t handle, pca9685_config_t config)
{
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    uint16_t freq = config.pwm_freq_hz ? config.pwm_freq_hz : PCA9685_DEFAULT_FREQ_HZ;
    uint8_t prescale = (uint8_t)((PCA9685_OSC_CLOCK_HZ / (4096.0f * (float)freq)) + 0.5f - 1.0f);

    uint8_t old_mode = 0;
    esp_err_t err = pca9685_read_reg(handle, PCA9685_REG_MODE1, &old_mode);
    if (err != ESP_OK) {
        return err;
    }

    uint8_t sleep_mode = (old_mode & ~PCA9685_MODE1_RESTART) | PCA9685_MODE1_SLEEP;
    err = pca9685_write_reg(handle, PCA9685_REG_MODE1, sleep_mode);
    if (err != ESP_OK) {
        return err;
    }

    err = pca9685_write_reg(handle, PCA9685_REG_PRESCALE, prescale);
    if (err != ESP_OK) {
        return err;
    }

    err = pca9685_write_reg(handle, PCA9685_REG_MODE2, PCA9685_MODE2_OUTDRV);
    if (err != ESP_OK) {
        return err;
    }

    err = pca9685_write_reg(handle, PCA9685_REG_MODE1, (old_mode & ~PCA9685_MODE1_SLEEP) | PCA9685_MODE1_AI);
    if (err != ESP_OK) {
        return err;
    }

    vTaskDelay(pdMS_TO_TICKS(5));

    return pca9685_write_reg(handle, PCA9685_REG_MODE1,
                             (old_mode & ~PCA9685_MODE1_SLEEP) | PCA9685_MODE1_AI | PCA9685_MODE1_RESTART);
}

esp_err_t pca9685_set_pwm(pca9685_handle_t handle, uint8_t channel, uint16_t off_val)
{
    if (handle == NULL || channel >= 16) {
        return ESP_ERR_INVALID_ARG;
    }

    if (off_val > 4095) {
        off_val = 4095;
    }

    uint8_t reg = PCA9685_REG_LED0_ON_L + (4 * channel);
    uint8_t buf[5] = {
        reg,
        0x00,                       // ON_L
        0x00,                       // ON_H
        (uint8_t)(off_val & 0xFF),  // OFF_L
        (uint8_t)((off_val >> 8) & 0x0F), // OFF_H
    };

    return i2c_master_transmit(handle->i2c_dev, buf, sizeof(buf), PCA9685_I2C_TIMEOUT_MS);
}

esp_err_t pca9685_delete(pca9685_handle_t handle)
{
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    esp_err_t err = i2c_master_bus_rm_device(handle->i2c_dev);
    free(handle);
    return err;
}
