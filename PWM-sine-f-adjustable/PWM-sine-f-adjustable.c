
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
#include "hardware/adc.h"
#include "hardware/uart.h"
#include "pico/binary_info.h"


#define ADC_NUM 0
#define ADC_PIN (26 + ADC_NUM)
#define ADC_VREF 3.0
#define ADC_RANGE (1 << 12)
#define ADC_CONVERT (ADC_VREF / (ADC_RANGE - 1))


uint16_t adc_val = 2048;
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


uint16_t map(float x, float lv, float hv, float LV, float HV) {
    float prop = (x - lv) / (hv - lv);
    return (uint16_t)(LV + (prop * (HV - LV)));

}

void on_pwm_wrap() {

    // Clear the interrupt flag that brought us here
    pwm_clear_irq(pwm_gpio_to_slice_num(PWM_OUT));
    adc_val = adc_last_result();
    //adc_val = adc_read();
    if (counter < 40000 / 16 / map(adc_val,100,2900,1,4096))
        counter++;
    else {
    
        dutycycle = PWM_OVERFLOW / 2 + sine_wave[i] * (PWM_OVERFLOW) / 2 / 256 - 1;
        // Square the fade value to make the LED's brightness appear more linear
        // Note this range matches with the wrap value
        pwm_set_both_levels(pwm_gpio_to_slice_num(PWM_OUT), dutycycle, dutycycle);
        pwm_set_both_levels(pwm_gpio_to_slice_num(PICO_DEFAULT_LED_PIN), map(adc_val, 100, 2900, 0, 4095), map(adc_val, 100, 2900, 0, 4095));
        i++;
        if (i == 16)
            i = 0;
        counter = 0;
    }
    
}


int main() {
    stdio_init_all();


    bi_decl(bi_program_description("Analog microphone example for Raspberry Pi Pico")); // for picotool
    bi_decl(bi_1pin_with_name(ADC_PIN, "ADC input pin"));
    // Tell the LED pin that the PWM is in charge of its value.
    gpio_set_function(PWM_OUT, GPIO_FUNC_PWM);
    gpio_set_function(PWM_OUT_INV, GPIO_FUNC_PWM);
    gpio_set_function(PICO_DEFAULT_LED_PIN, GPIO_FUNC_PWM);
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
    pwm_set_clkdiv(slice_num, 1);

    pwm_set_output_polarity(slice_num, true, false);
    // Load the configuration into our PWM slice, and set it running.
    pwm_set_enabled(slice_num, true);

    pwm_set_wrap(pwm_gpio_to_slice_num(PICO_DEFAULT_LED_PIN), PWM_OVERFLOW);
    // Set divider, reduces counter clock to sysclock/this value
    pwm_set_clkdiv(pwm_gpio_to_slice_num(PICO_DEFAULT_LED_PIN), 1);
    pwm_set_output_polarity(pwm_gpio_to_slice_num(PICO_DEFAULT_LED_PIN), true, true);
    // Load the configuration into our PWM slice, and set it running.
    pwm_set_enabled(pwm_gpio_to_slice_num(PICO_DEFAULT_LED_PIN), true);

    // Everything after this point happens in the PWM interrupt handler, so we
    // can twiddle our thumbs
    adc_init();
    adc_gpio_init(ADC_PIN);
    adc_select_input(ADC_NUM);

    adc_run(true);

    while (1)
        tight_loop_contents();


}

