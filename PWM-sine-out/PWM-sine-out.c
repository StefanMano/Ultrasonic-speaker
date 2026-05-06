
/**
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

 // Fade an LED between low and high brightness. An interrupt handler updates
 // the PWM slice's output level each time the counter wraps.

#include "pico/stdlib.h"
#include <stdio.h>
#include "pico/time.h"
#include "hardware/irq.h"
#include "hardware/pwm.h"
#include "hardware/gpio.h"
#include "hardware/uart.h"
#include "pico/binary_info.h"



#define PWM_OVERFLOW 3125
#define PWM_OUT 6
#define PWM_OUT_INV 7


uint8_t  sine_wave[16] = {
0x80,0xb0,0xda,0xf5,0xff,0xf5,0xda,0xb0,
0x80,0x4f,0x25,0x0a,0x00,0x0a,0x25,0x4f
};

uint16_t counter = 0;
uint8_t i = 0;
uint16_t dutycycle;

#ifdef PICO_DEFAULT_LED_PIN
void on_pwm_wrap() {

    // Clear the interrupt flag that brought us here
    pwm_clear_irq(pwm_gpio_to_slice_num(PICO_DEFAULT_LED_PIN));
    //adc_val = adc_read();
    if (counter < 40000 / 16/600)
        counter++;
    else{

    dutycycle = PWM_OVERFLOW/2+sine_wave[i]*(PWM_OVERFLOW)/2/256-1;
    // Square the fade value to make the LED's brightness appear more linear
    // Note this range matches with the wrap value
    pwm_set_both_levels(pwm_gpio_to_slice_num(PWM_OUT), dutycycle, dutycycle);
    i++;
    if (i == 16)
        i = 0;
    counter = 0;
    }
}
#endif

int main() {

    // Tell the LED pin that the PWM is in charge of its value.
    gpio_set_function(PWM_OUT, GPIO_FUNC_PWM);
    gpio_set_function(PWM_OUT_INV, GPIO_FUNC_PWM);
    // Figure out which slice we just connected to the LED pin
    uint slice_num = pwm_gpio_to_slice_num(PWM_OUT);

    // Mask our slice's IRQ output into the PWM block's single interrupt line,
    // and register our interrupt handler
    pwm_clear_irq(slice_num);
    pwm_set_irq_enabled(slice_num, true);
    irq_set_exclusive_handler(PWM_IRQ_WRAP, on_pwm_wrap);
    irq_set_enabled(PWM_IRQ_WRAP, true);

    // Get some sensible defaults for the slice configuration. By default, the
    // counter is allowed to wrap over its maximum range (0 to 2**16-1)

    pwm_set_wrap(slice_num, PWM_OVERFLOW);
    // Set divider, reduces counter clock to sysclock/this value
    pwm_set_clkdiv(slice_num,1);

    pwm_set_output_polarity(slice_num, true, false);
    // Load the configuration into our PWM slice, and set it running.
    pwm_set_enabled(slice_num, true);

    // Everything after this point happens in the PWM interrupt handler, so we
    // can twiddle our thumbs
    

    while (1)
        tight_loop_contents();


}

