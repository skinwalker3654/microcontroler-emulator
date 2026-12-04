#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#define GPIO_BASE 0xF000

#define GPIO_DIR_ADDR  (GPIO_BASE + 0)
#define GPIO_OUT_ADDR  (GPIO_BASE + 1)
#define GPIO_IN_ADDR   (GPIO_BASE + 2)
#define GPIO_PINS_ADDR (GPIO_BASE + 3)

typedef struct {
    uint8_t direction;
    uint8_t output;
    uint8_t input;
    uint8_t pins;
} GPIO;

GPIO gpio_init(void);

int gpio_read(GPIO *gpio, uint16_t addr, uint8_t *out);
int gpio_write(GPIO *gpio, uint16_t addr, uint8_t value);
void _gpio_set_input(GPIO *gpio, uint8_t value);

#endif

