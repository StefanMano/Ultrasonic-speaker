add_executable(PWM-sine-f-adjustable
        PWM-sine-f-adjustable.c
        )

# pull in common dependencies and adc hardware support
target_link_libraries(PWM-sine-f-adjustable pico_stdlib hardware_adc hardware_pwm)

# create map/bin/hex file etc.
pico_add_extra_outputs(PWM-sine-f-adjustable)

# add url via pico_set_program_url
example_auto_set_url(PWM-sine-f-adjustable)