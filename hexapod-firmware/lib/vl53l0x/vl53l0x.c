#include "vl53l0x.h"
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_timer.h"

static const char *TAG = "VL53L0X";

#define VL53L0X_I2C_TIMEOUT_MS         100
#define VL53L0X_MEASURE_TIMEOUT_MS     200

// Основные регистры VL53L0X
#define REG_SYSRANGE_START                         0x00
#define REG_SYSTEM_SEQUENCE_CONFIG                 0x01
#define REG_SYSTEM_INTERRUPT_CONFIG_GPIO           0x0A
#define REG_SYSTEM_INTERRUPT_CLEAR                 0x0B
#define REG_RESULT_INTERRUPT_STATUS                0x13
#define REG_RESULT_RANGE_STATUS                    0x14
#define REG_MSRC_CONFIG_CONTROL                    0x60
#define REG_FINAL_RANGE_CONFIG_MIN_COUNT_RATE_RTN  0x44
#define REG_VHV_CONFIG_PAD_SCL_SDA_EXTSUP_HV       0x89
#define REG_I2C_SLAVE_DEVICE_ADDRESS               0x8A
#define REG_GPIO_HV_MUX_ACTIVE_HIGH                0x84
#define REG_IDENTIFICATION_MODEL_ID                0xC0

#define VL53L0X_EXPECTED_MODEL_ID                  0xEE

struct vl53l0x_dev_t {
    i2c_master_dev_handle_t i2c_dev;
    uint8_t address;
    uint8_t stop_variable;
    int16_t offset_mm;
};

static esp_err_t wr_u8(i2c_master_dev_handle_t dev, uint8_t reg, uint8_t val)
{
    uint8_t buf[2] = { reg, val };
    return i2c_master_transmit(dev, buf, sizeof(buf), VL53L0X_I2C_TIMEOUT_MS);
}

static esp_err_t wr_u16(i2c_master_dev_handle_t dev, uint8_t reg, uint16_t val)
{
    uint8_t buf[3] = { reg, (uint8_t)(val >> 8), (uint8_t)(val & 0xFF) };
    return i2c_master_transmit(dev, buf, sizeof(buf), VL53L0X_I2C_TIMEOUT_MS);
}

static esp_err_t rd_u8(i2c_master_dev_handle_t dev, uint8_t reg, uint8_t *val)
{
    return i2c_master_transmit_receive(dev, &reg, 1, val, 1, VL53L0X_I2C_TIMEOUT_MS);
}

static esp_err_t rd_u16(i2c_master_dev_handle_t dev, uint8_t reg, uint16_t *val)
{
    uint8_t buf[2] = { 0 };
    esp_err_t err = i2c_master_transmit_receive(dev, &reg, 1, buf, 2, VL53L0X_I2C_TIMEOUT_MS);
    if (err == ESP_OK) {
        *val = ((uint16_t)buf[0] << 8) | buf[1];
    }
    return err;
}

static esp_err_t perform_single_ref_calibration(i2c_master_dev_handle_t dev, uint8_t vhv_init_byte)
{
    esp_err_t err = wr_u8(dev, REG_SYSRANGE_START, 0x01 | vhv_init_byte);
    if (err != ESP_OK) return err;

    int64_t start_us = esp_timer_get_time();
    uint8_t status = 0;
    do {
        err = rd_u8(dev, REG_RESULT_INTERRUPT_STATUS, &status);
        if (err != ESP_OK) return err;
        if ((esp_timer_get_time() - start_us) > (int64_t)VL53L0X_MEASURE_TIMEOUT_MS * 1000) {
            return ESP_ERR_TIMEOUT;
        }
        vTaskDelay(pdMS_TO_TICKS(2));
    } while ((status & 0x07) == 0);

    err = wr_u8(dev, REG_SYSTEM_INTERRUPT_CLEAR, 0x01);
    if (err != ESP_OK) return err;

    return wr_u8(dev, REG_SYSRANGE_START, 0x00);
}

static esp_err_t load_default_tuning(i2c_master_dev_handle_t dev)
{
    static const uint8_t tuning[][2] = {
        {0xFF, 0x01}, {0x00, 0x00}, {0xFF, 0x00}, {0x09, 0x00},
        {0x10, 0x00}, {0x11, 0x00}, {0x24, 0x01}, {0x25, 0xFF},
        {0x75, 0x00}, {0xFF, 0x01}, {0x4E, 0x2C}, {0x48, 0x00},
        {0x30, 0x20}, {0xFF, 0x00}, {0x30, 0x09}, {0x54, 0x00},
        {0x31, 0x04}, {0x32, 0x03}, {0x40, 0x83}, {0x46, 0x25},
        {0x60, 0x00}, {0x27, 0x00}, {0x50, 0x06}, {0x51, 0x00},
        {0x52, 0x96}, {0x56, 0x08}, {0x57, 0x30}, {0x61, 0x00},
        {0x62, 0x00}, {0x64, 0x00}, {0x65, 0x00}, {0x66, 0xA0},
        {0xFF, 0x01}, {0x22, 0x32}, {0x47, 0x14}, {0x49, 0xFF},
        {0x4A, 0x00}, {0xFF, 0x00}, {0x7A, 0x0A}, {0x7B, 0x00},
        {0x78, 0x21}, {0xFF, 0x01}, {0x23, 0x34}, {0x42, 0x00},
        {0x44, 0xFF}, {0x45, 0x26}, {0x46, 0x05}, {0x40, 0x40},
        {0x0E, 0x06}, {0x20, 0x1A}, {0x43, 0x40}, {0xFF, 0x00},
        {0x34, 0x03}, {0x35, 0x44}, {0xFF, 0x01}, {0x31, 0x04},
        {0x4B, 0x09}, {0x4C, 0x05}, {0x4D, 0x04}, {0xFF, 0x00},
        {0x44, 0x00}, {0x45, 0x20}, {0x47, 0x08}, {0x48, 0x28},
        {0x67, 0x00}, {0x70, 0x04}, {0x71, 0x01}, {0x72, 0xFE},
        {0x76, 0x00}, {0x77, 0x00}, {0xFF, 0x01}, {0x0D, 0x01},
        {0xFF, 0x00}, {0x80, 0x01}, {0x01, 0xF8}, {0xFF, 0x01},
        {0x8E, 0x01}, {0x00, 0x01}, {0xFF, 0x00}, {0x80, 0x00},
    };

    for (size_t i = 0; i < sizeof(tuning) / sizeof(tuning[0]); i++) {
        esp_err_t err = wr_u8(dev, tuning[i][0], tuning[i][1]);
        if (err != ESP_OK) {
            return err;
        }
    }
    return ESP_OK;
}

static esp_err_t vl53l0x_configure_sensor(struct vl53l0x_dev_t *sensor)
{
    i2c_master_dev_handle_t dev = sensor->i2c_dev;
    uint8_t model_id = 0;
    esp_err_t err = rd_u8(dev, REG_IDENTIFICATION_MODEL_ID, &model_id);
    if (err != ESP_OK) {
        return err;
    }
    if (model_id != VL53L0X_EXPECTED_MODEL_ID) {
        return ESP_ERR_INVALID_RESPONSE;
    }

    // Режим 2.8V I/O (стандарт для модулей GY-530 / Pololu с регулятором)
    uint8_t vhv = 0;
    if ((err = rd_u8(dev, REG_VHV_CONFIG_PAD_SCL_SDA_EXTSUP_HV, &vhv)) != ESP_OK) return err;
    if ((err = wr_u8(dev, REG_VHV_CONFIG_PAD_SCL_SDA_EXTSUP_HV, vhv | 0x01)) != ESP_OK) return err;

    // Стандартный режим I2C + чтение stop_variable
    if ((err = wr_u8(dev, 0x88, 0x00)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0x80, 0x01)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0xFF, 0x01)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0x00, 0x00)) != ESP_OK) return err;
    if ((err = rd_u8(dev, 0x91, &sensor->stop_variable)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0x00, 0x01)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0xFF, 0x00)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0x80, 0x00)) != ESP_OK) return err;

    // Отключение MSRC и TCC пределов
    uint8_t msrc = 0;
    if ((err = rd_u8(dev, REG_MSRC_CONFIG_CONTROL, &msrc)) != ESP_OK) return err;
    if ((err = wr_u8(dev, REG_MSRC_CONFIG_CONTROL, msrc | 0x12)) != ESP_OK) return err;

    // Порог сигнала 0.25 MCPS (0.25 * 128 = 32)
    if ((err = wr_u16(dev, REG_FINAL_RANGE_CONFIG_MIN_COUNT_RATE_RTN, 32)) != ESP_OK) return err;
    if ((err = wr_u8(dev, REG_SYSTEM_SEQUENCE_CONFIG, 0xFF)) != ESP_OK) return err;

    // Загрузка стандартных таблиц настройки ST
    if ((err = load_default_tuning(dev)) != ESP_OK) return err;

    // Настройка прерывания: new sample ready, active low
    if ((err = wr_u8(dev, REG_SYSTEM_INTERRUPT_CONFIG_GPIO, 0x04)) != ESP_OK) return err;
    uint8_t gpio_hv = 0;
    if ((err = rd_u8(dev, REG_GPIO_HV_MUX_ACTIVE_HIGH, &gpio_hv)) != ESP_OK) return err;
    if ((err = wr_u8(dev, REG_GPIO_HV_MUX_ACTIVE_HIGH, gpio_hv & ~0x10)) != ESP_OK) return err;
    if ((err = wr_u8(dev, REG_SYSTEM_INTERRUPT_CLEAR, 0x01)) != ESP_OK) return err;

    // Последовательность шагов измерения (MSRC + PRE_RANGE + FINAL_RANGE)
    if ((err = wr_u8(dev, REG_SYSTEM_SEQUENCE_CONFIG, 0xE8)) != ESP_OK) return err;

    // Калибровка VHV и фазы
    if ((err = wr_u8(dev, REG_SYSTEM_SEQUENCE_CONFIG, 0x01)) != ESP_OK) return err;
    if ((err = perform_single_ref_calibration(dev, 0x40)) != ESP_OK) return err;

    if ((err = wr_u8(dev, REG_SYSTEM_SEQUENCE_CONFIG, 0x02)) != ESP_OK) return err;
    if ((err = perform_single_ref_calibration(dev, 0x00)) != ESP_OK) return err;

    if ((err = wr_u8(dev, REG_SYSTEM_SEQUENCE_CONFIG, 0xE8)) != ESP_OK) return err;

    ESP_LOGI(TAG, "VL53L0X инициализирован по адресу 0x%02X", sensor->address);
    return ESP_OK;
}

static esp_err_t vl53l0x_boot_and_assign(i2c_master_bus_handle_t bus_handle,
                                         gpio_num_t xshut_pin,
                                         uint8_t new_addr,
                                         vl53l0x_handle_t *out_handle)
{
    *out_handle = NULL;

    // Выводим конкретный датчик из сброса
    gpio_set_level(xshut_pin, 1);
    vTaskDelay(pdMS_TO_TICKS(15));

    // Временный хэндл на заводской адрес 0x29 для смены адреса
    i2c_device_config_t default_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = VL53L0X_DEFAULT_ADDR,
        .scl_speed_hz = VL53L0X_I2C_SPEED_HZ,
    };
    i2c_master_dev_handle_t temp_dev = NULL;
    esp_err_t err = i2c_master_bus_add_device(bus_handle, &default_cfg, &temp_dev);
    if (err != ESP_OK) {
        return err;
    }

    err = wr_u8(temp_dev, REG_I2C_SLAVE_DEVICE_ADDRESS, new_addr & 0x7F);
    i2c_master_bus_rm_device(temp_dev);
    if (err != ESP_OK) {
        return err;
    }

    vTaskDelay(pdMS_TO_TICKS(5));

    struct vl53l0x_dev_t *sensor = calloc(1, sizeof(struct vl53l0x_dev_t));
    if (sensor == NULL) {
        return ESP_ERR_NO_MEM;
    }
    sensor->address = new_addr;

    i2c_device_config_t assigned_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = new_addr,
        .scl_speed_hz = VL53L0X_I2C_SPEED_HZ,
    };
    err = i2c_master_bus_add_device(bus_handle, &assigned_cfg, &sensor->i2c_dev);
    if (err != ESP_OK) {
        free(sensor);
        return err;
    }

    err = vl53l0x_configure_sensor(sensor);
    if (err != ESP_OK) {
        i2c_master_bus_rm_device(sensor->i2c_dev);
        free(sensor);
        return err;
    }

    *out_handle = sensor;
    return ESP_OK;
}

esp_err_t vl53l0x_init_pair(i2c_master_bus_handle_t bus_handle,
                            gpio_num_t xshut_1, uint8_t addr_1, vl53l0x_handle_t *out_dev_1,
                            gpio_num_t xshut_2, uint8_t addr_2, vl53l0x_handle_t *out_dev_2)
{
    if (bus_handle == NULL || out_dev_1 == NULL || out_dev_2 == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    *out_dev_1 = NULL;
    *out_dev_2 = NULL;

    // Конфигурируем оба XSHUT на выход и удерживаем в LOW
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << xshut_1) | (1ULL << xshut_2),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    esp_err_t err = gpio_config(&io_conf);
    if (err != ESP_OK) {
        return err;
    }

    gpio_set_level(xshut_1, 0);
    gpio_set_level(xshut_2, 0);
    vTaskDelay(pdMS_TO_TICKS(15));

    esp_err_t err1 = vl53l0x_boot_and_assign(bus_handle, xshut_1, addr_1, out_dev_1);
    esp_err_t err2 = vl53l0x_boot_and_assign(bus_handle, xshut_2, addr_2, out_dev_2);

    if (err1 != ESP_OK && err2 != ESP_OK) {
        return err1;
    }
    return ESP_OK;
}

esp_err_t vl53l0x_set_offset_mm(vl53l0x_handle_t handle, int16_t offset_mm)
{
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    handle->offset_mm = offset_mm;
    return ESP_OK;
}

esp_err_t vl53l0x_read_range_mm(vl53l0x_handle_t handle, uint16_t *distance_mm)
{
    if (handle == NULL || distance_mm == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    i2c_master_dev_handle_t dev = handle->i2c_dev;
    esp_err_t err;

    if ((err = wr_u8(dev, 0x80, 0x01)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0xFF, 0x01)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0x00, 0x00)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0x91, handle->stop_variable)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0x00, 0x01)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0xFF, 0x00)) != ESP_OK) return err;
    if ((err = wr_u8(dev, 0x80, 0x00)) != ESP_OK) return err;

    if ((err = wr_u8(dev, REG_SYSRANGE_START, 0x01)) != ESP_OK) return err;

    int64_t start_us = esp_timer_get_time();
    uint8_t status = 0;
    do {
        err = rd_u8(dev, REG_RESULT_INTERRUPT_STATUS, &status);
        if (err != ESP_OK) return err;
        if ((esp_timer_get_time() - start_us) > (int64_t)VL53L0X_MEASURE_TIMEOUT_MS * 1000) {
            return ESP_ERR_TIMEOUT;
        }
        vTaskDelay(pdMS_TO_TICKS(2));
    } while ((status & 0x07) == 0);

    uint16_t range = 0;
    err = rd_u16(dev, REG_RESULT_RANGE_STATUS + 10, &range);
    if (err != ESP_OK) return err;

    wr_u8(dev, REG_SYSTEM_INTERRUPT_CLEAR, 0x01);

    if (range > 0 && range < VL53L0X_OUT_OF_RANGE_MM) {
        int32_t calibrated = (int32_t)range + (int32_t)handle->offset_mm;
        if (calibrated < 0) {
            calibrated = 0;
        } else if (calibrated >= VL53L0X_OUT_OF_RANGE_MM) {
            calibrated = VL53L0X_OUT_OF_RANGE_MM - 1;
        }
        range = (uint16_t)calibrated;
    }

    *distance_mm = range;
    return ESP_OK;
}

esp_err_t vl53l0x_delete(vl53l0x_handle_t handle)
{
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    esp_err_t err = i2c_master_bus_rm_device(handle->i2c_dev);
    free(handle);
    return err;
}
