add_executable(ADC_in_PWM_out
        ADC_in_PWM_out.c
        )

# pull in common dependencies and adc hardware support
target_link_libraries(ADC_in_PWM_out pico_stdlib hardware_adc hardware_pwm)

# create map/bin/hex file etc.
pico_add_extra_outputs(ADC_in_PWM_out)

# add url via pico_set_program_url
example_auto_set_url(ADC_in_PWM_out)