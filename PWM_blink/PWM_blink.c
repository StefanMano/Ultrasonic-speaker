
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

#ifdef PICO_DEFAULT_LED_PIN
void on_pwm_wrap() {
    
    // Clear the interrupt flag that brought us here
    pwm_clear_irq(pwm_gpio_to_slice_num(PICO_DEFAULT_LED_PIN));
	//adc_val = adc_read();
    adc_val = adc_last_result();
    // Square the fade value to make the LED's brightness appear more linear
    // Note this range matches with the wrap value
    pwm_set_chan_level(pwm_gpio_to_slice_num(PICO_DEFAULT_LED_PIN), PWM_CHAN_A, (adc_val*3.3f/2.8f-400)); // scale 0.06-2.85 ->0-3.3
}
#endif

int main() {
#ifndef PICO_DEFAULT_LED_PIN
#warning pwm / led_fade example requires a board with a regular LED
#else
    
	
	stdio_init_all();
    

    bi_decl(bi_program_description("Analog microphone example for Raspberry Pi Pico")); // for picotool
    bi_decl(bi_1pin_with_name(ADC_PIN, "ADC input pin"));

    adc_init();
    adc_gpio_init(ADC_PIN);
    adc_select_input(ADC_NUM);




    // Tell the LED pin that the PWM is in charge of its value.
    gpio_set_function(PICO_DEFAULT_LED_PIN, GPIO_FUNC_PWM);
    // Figure out which slice we just connected to the LED pin
    uint slice_num = pwm_gpio_to_slice_num(PICO_DEFAULT_LED_PIN);

    // Mask our slice's IRQ output into the PWM block's single interrupt line,
    // and register our interrupt handler
    pwm_clear_irq(slice_num);
    pwm_set_irq_enabled(slice_num, true);
    irq_set_exclusive_handler(PWM_IRQ_WRAP, on_pwm_wrap);
    irq_set_enabled(PWM_IRQ_WRAP, true);

    // Get some sensible defaults for the slice configuration. By default, the
    // counter is allowed to wrap over its maximum range (0 to 2**16-1)
    
    pwm_set_wrap(slice_num, 4096);
    // Set divider, reduces counter clock to sysclock/this value
    pwm_set_clkdiv(slice_num, 100);
    pwm_set_output_polarity(slice_num, true, true);
    // Load the configuration into our PWM slice, and set it running.
    pwm_set_enabled(slice_num, true);

    // Everything after this point happens in the PWM interrupt handler, so we
    // can twiddle our thumbs
	adc_run(true);

    while (1)
		tight_loop_contents();
        
#endif
}

