#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#define GPIO_BASE 0xF000

#define GPIO_DIR_ADDR  (GPIO_BASE + 0)
#define GPIO_OUT_ADDR  (GPIO_BASE + 2)
#define GPIO_IN_ADDR   (GPIO_BASE + 4)
#define GPIO_PINS_ADDR (GPIO_BASE + 6)

typedef struct {
    uint16_t direction;
    uint16_t output;
    uint16_t input;
    uint16_t pins;
} GPIO;

GPIO gpio_init(void);

int gpio_read(GPIO *gpio, uint16_t addr, uint16_t *out);
int gpio_write(GPIO *gpio, uint16_t addr, uint16_t value);
void _gpio_set_input(GPIO *gpio, uint16_t value);

#endif

