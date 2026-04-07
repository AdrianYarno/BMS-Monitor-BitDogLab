#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/i2c.h"

#define I2C_PORT i2c0

// Função básica para o LCD
void lcd_byte(uint8_t val, int mode) {
    uint8_t h = mode | (val & 0xF0) | 0x08 | 0x04;
    uint8_t l = mode | ((val << 4) & 0xF0) | 0x08 | 0x04;
    i2c_write_blocking(I2C_PORT, 0x27, &h, 1, false);
    h -= 0x04;
    i2c_write_blocking(I2C_PORT, 0x27, &h, 1, false);
    i2c_write_blocking(I2C_PORT, 0x27, &l, 1, false);
    l -= 0x04;
    i2c_write_blocking(I2C_PORT, 0x27, &l, 1, false);
}

int main() {
    // Inicializa I2C e ADC
    i2c_init(I2C_PORT, 100000);
    gpio_set_function(4, GPIO_FUNC_I2C);
    gpio_set_function(5, GPIO_FUNC_I2C);
    gpio_pull_up(4); gpio_pull_up(5);
    adc_init();
    adc_gpio_init(26);

    // CONFIGURAÇÃO DOS PINOS (O QUE FAZ ACENDER)
    gpio_init(12); gpio_set_dir(12, GPIO_OUT); // Verde
    gpio_init(13); gpio_set_dir(13, GPIO_OUT); // Vermelho
    gpio_init(21); gpio_set_dir(21, GPIO_OUT); // Buzzer

    // Inicializa o LCD
    lcd_byte(0x03, 0); lcd_byte(0x03, 0); lcd_byte(0x03, 0); lcd_byte(0x02, 0);
    lcd_byte(0x28, 0); lcd_byte(0x0C, 0); lcd_byte(0x01, 0);
    
    char msg[16];

    while (1) {
        adc_select_input(0);
        float t = (adc_read() * 100.0f) / 4095.0f;

        // Escreve no LCD
        lcd_byte(0x80, 0);
        sprintf(msg, "TEMP: %.1f C   ", t);
        for(int i=0; msg[i]; i++) lcd_byte(msg[i], 1);

        // LÓGICA DOS LEDS
        if (t > 60.0) {
            gpio_put(13, 1); // LIGA VERMELHO
            gpio_put(12, 0); // DESLIGA VERDE
            gpio_put(21, 1); // LIGA SOM
        } else {
            gpio_put(13, 0); // DESLIGA VERMELHO
            gpio_put(12, 1); // LIGA VERDE
            gpio_put(21, 0); // DESLIGA SOM
        }
        sleep_ms(200);
    }
}
