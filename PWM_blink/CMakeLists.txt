add_executable(PWM_blink
        PWM_blink.c
        )

# pull in common dependencies and adc hardware support
target_link_libraries(PWM_blink pico_stdlib hardware_adc hardware_pwm)

# create map/bin/hex file etc.
pico_add_extra_outputs(PWM_blink)

# add url via pico_set_program_url
example_auto_set_url(PWM_blink)