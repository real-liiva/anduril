// Lumintop FWAA PWM helper functions
// Copyright (C) 2019-2023 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

void set_level_zero();

void set_level_main(uint8_t level);
bool gradual_tick_main(uint8_t gt);


Channel channels[] = {
    { // main LEDs
        .set_level    = set_level_main,
        .gradual_tick = gradual_tick_main
    },
};


void set_level_zero() {
    CH1_PWM = 0;
    CH2_PWM = 0;
}

// TODO: implement delta-sigma modulation for better low modes

static inline PWM_DATATYPE pwm_helper(uint8_t channel, uint8_t level){

    _Static_assert(sizeof(pwm1_levels) / sizeof(pwm1_levels[0]) == RAMP_SIZE);

    switch (channel)
    {
    case 1:
        if ((level == (RAMP_SIZE-1)) && TURBO_LINEAR_DISABLE) return 0;
        else return (level>=MAX_1x7135) ? 255 : PWM_GET(pwm1_levels, level);
    case 2:
        return (level>=MAX_1x7135) ? PWM_GET(pwm1_levels, level) : 0; 
    default:
        return 0;
    }
}

// single set of LEDs with 2 stacked power channels, FET+1
void set_level_main(uint8_t level) {
    PWM_DATATYPE ch1_pwm = pwm_helper(1, level);
    PWM_DATATYPE ch2_pwm = pwm_helper(2, level);

    CH1_PWM = ch1_pwm;
    CH2_PWM = ch2_pwm;
}

bool gradual_tick_main(uint8_t gt) {
    PWM_DATATYPE pwm1 = pwm_helper(1, gt);
    PWM_DATATYPE pwm2 = pwm_helper(2, gt);

    GRADUAL_ADJUST_STACKED(pwm1, CH1_PWM, PWM_TOP_INIT);
    GRADUAL_ADJUST_SIMPLE (pwm2, CH2_PWM);

    if (   (pwm1 == CH1_PWM)
        && (pwm2 == CH2_PWM)
       ) {
        return true;  // done
    }
    return false;  // not done yet
}

