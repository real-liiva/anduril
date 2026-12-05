#pragma once

void set_level_zero();

void set_level_main(uint8_t level);

Channel channels[] = {
    { // main LEDs
        .set_level    = set_level_main,
    }
};

void set_level_zero() {
    CH1_PWM = 0;
}

void set_level_main(uint8_t level) {
    PWM_DATATYPE ch1_pwm = PWM_GET(pwm1_levels, level);

    CH1_PWM = ch1_pwm;
}