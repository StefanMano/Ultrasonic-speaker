add_executable(PWM-sine-out
        PWM-sine-out.c
        )

# pull in common dependencies and adc hardware support
target_link_libraries(PWM-sine-out pico_stdlib hardware_pwm)

# create map/bin/hex file etc.
pico_add_extra_outputs(PWM-sine-out)

# add url via pico_set_program_url
example_auto_set_url(PWM-sine-out)