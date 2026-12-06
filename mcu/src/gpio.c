#include "../header/gpio.h"

GPIO gpio_init(void) {
    return (GPIO){0};
}

static void gpio_update_pins(GPIO *gpio) {
    gpio->pins = (gpio->output & gpio->direction) | (gpio->input & ~gpio->direction);
}

int gpio_read(GPIO *gpio, uint16_t addr, uint16_t *out) {
    switch(addr) {
        case GPIO_DIR_ADDR:
            *out = gpio->direction;
            return 1;
        case GPIO_OUT_ADDR:
            *out = gpio->output;
            return 1;
        case GPIO_IN_ADDR:
            *out = gpio->input;
            return 1;
        case GPIO_PINS_ADDR:
            *out = gpio->pins;
            return 1;
    }

    return 0;
}

int gpio_write(GPIO *gpio, uint16_t addr, uint16_t value) {
    switch(addr) {
        case GPIO_DIR_ADDR:
            gpio->direction = value;
            gpio_update_pins(gpio);
            return 1;
        case GPIO_OUT_ADDR:
            gpio->output = value;
            gpio_update_pins(gpio);
            return 1;
    }

    return 0;
}

void _gpio_set_input(GPIO *gpio, uint16_t value) {
    gpio->input = value;
    gpio_update_pins(gpio);
}
