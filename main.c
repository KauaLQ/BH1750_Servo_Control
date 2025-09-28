#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/i2c.h"
#include "hardware/pwm.h"

// BH1750 (I2C)
#define I2C_PORT_BH1750 i2c1
#define SDA_PIN_BH1750 2
#define SCL_PIN_BH1750 3
#define BH1750_ADDR 0x23

// Servo (PWM)
#define SERVO_PIN 0
#define SERVO_NEUTRAL_US 1500.0f   // neutro = parado
#define SERVO_RANGE_US   1000.0f   // ±1000us (500–2500 us)
static volatile int8_t g_speed = 0;  // -100 a +100

// --- BH1750 ---
void bh1750_init() {
    uint8_t power_on_cmd = 0x01;
    uint8_t cont_high_res_mode = 0x10;

    i2c_write_blocking(I2C_PORT_BH1750, BH1750_ADDR, &power_on_cmd, 1, false);
    sleep_ms(10);
    i2c_write_blocking(I2C_PORT_BH1750, BH1750_ADDR, &cont_high_res_mode, 1, false);
}

float bh1750_read_lux() {
    uint8_t buffer[2];
    int ret = i2c_read_blocking(I2C_PORT_BH1750, BH1750_ADDR, buffer, 2, false);
    if (ret != 2) return -1.0;
    uint16_t raw = (buffer[0] << 8) | buffer[1];
    return raw / 1.2;
}

// --- Servo ---
void servo_init() {
    gpio_set_function(SERVO_PIN, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(SERVO_PIN);

    pwm_config cfg = pwm_get_default_config();
    pwm_config_set_clkdiv(&cfg, 125.0f);   // 1 tick = 1 µs
    pwm_config_set_wrap(&cfg, 20000 - 1);  // 20ms período
    pwm_init(slice, &cfg, true);
}

// Ajusta pulso em us
void servo_pulse_us(float us) {
    uint slice = pwm_gpio_to_slice_num(SERVO_PIN);
    uint chan  = pwm_gpio_to_channel(SERVO_PIN);
    pwm_set_chan_level(slice, chan, (uint16_t)(us));
}

// Define velocidade (-100 = máx anti-horário, 0 = parado, +100 = máx horário)
void servo_set_speed(int8_t speed) {
    if (speed < -100) speed = -100;
    if (speed > 100)  speed = 100;
    g_speed = speed;

    float us = SERVO_NEUTRAL_US + (speed / 100.0f) * SERVO_RANGE_US;
    servo_pulse_us(us);
    printf("Velocidade: %d\n", g_speed);
}

int main() {
    stdio_init_all();
    sleep_ms(3000);
    printf("\n=== Iniciando Sensor BH1750 + Servo ===\n");

    // I2C BH1750
    i2c_init(I2C_PORT_BH1750, 100 * 1000);
    gpio_set_function(SDA_PIN_BH1750, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN_BH1750, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN_BH1750);
    gpio_pull_up(SCL_PIN_BH1750);
    bh1750_init();

    // Servo
    servo_init();
    servo_set_speed(0); // inicia parado

    while (true) {
        float lux = bh1750_read_lux();
        if (lux < 0) {
            printf("Falha ao ler sensor!\n");
            servo_set_speed(0); // garante servo parado
            sleep_ms(500);
            continue;
        }

        printf("Luminosidade: %.2f lux\n", lux);

        // Mapeamento: 0 lux → -100%, 100 lux → 0%, 200 lux → +100%
        float speed = (lux - 100.0f);

        // Saturação
        if (speed < -100) speed = -100;
        if (speed > 100)  speed = 100;

        // Deadzone de ±10% para evitar oscilações
        if (speed > -10 && speed < 10) {
            speed = 0;
        }

        servo_set_speed((int8_t)speed);
        printf("Velocidade servo: %.1f%%\n", speed);

        sleep_ms(500);
    }
}