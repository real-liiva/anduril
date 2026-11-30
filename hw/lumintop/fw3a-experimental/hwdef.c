// BLF/TLF FW3A PWM helper functions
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
    #ifdef CH3_PIN
        CH3_PWM = 0;
    #endif
}

// TODO: implement delta-sigma modulation for better low modes

// single set of LEDs with 3 stacked power channels, FET+N+1
// (or just use N+1 on the no-FET model or FET+1 model)

static inline PWM_DATATYPE pwm_helper(uint8_t channel, uint8_t level){

    //_Static_assert(sizeof(pwm1_levels) / sizeof(pwm1_levels[0]) == RAMP_SIZE);

    switch (channel)
    {
    case 1:
        if ((level == (RAMP_SIZE-1)) && TURBO_LINEAR_DISABLE) return 0;
        else return (level>=MAX_1x7135) ? 255 : PWM_GET(pwm1_levels, level);
    case 2:
        if (((level == (RAMP_SIZE-1)) && TURBO_LINEAR_DISABLE) || (level<MAX_1x7135)) return 0;
        else return (level>=MAX_Nx7135) ? 255 : PWM_GET(pwm1_levels, level);
    #ifdef CH3_PIN
    case 3:
        return (level>=MAX_Nx7135) ? PWM_GET(pwm1_levels, level) : 0;     
    #endif    
    default:
        return 0;
    }
}

void set_level_main(uint8_t level) { //level passed to this is 0-indexed
    PWM_DATATYPE ch1_pwm = pwm_helper(1, level);
    PWM_DATATYPE ch2_pwm = pwm_helper(2, level);
    #ifdef CH3_PIN
        PWM_DATATYPE ch3_pwm = pwm_helper(3, level);
    #endif

    CH1_PWM = ch1_pwm;
    CH2_PWM = ch2_pwm;
    #ifdef CH3_PIN
        CH3_PWM = ch3_pwm;
    #endif
}

bool gradual_tick_main(uint8_t gt) {
    PWM_DATATYPE pwm1 = pwm_helper(1, gt);
    PWM_DATATYPE pwm2 = pwm_helper(2, gt);
    #ifdef CH3_PIN
        PWM_DATATYPE pwm3 = pwm_helper(3, gt);
    #endif

    GRADUAL_ADJUST_STACKED(pwm1, CH1_PWM, PWM_TOP_INIT);
    #ifdef CH3_PIN
        GRADUAL_ADJUST_STACKED(pwm2, CH2_PWM, PWM_TOP_INIT);
        GRADUAL_ADJUST_SIMPLE (pwm3, CH3_PWM);
    #else
        GRADUAL_ADJUST_SIMPLE (pwm2, CH2_PWM);
    #endif

    if (   (pwm1 == CH1_PWM)
        && (pwm2 == CH2_PWM)
        #ifdef CH3_PIN
            && (pwm3 == CH3_PWM)
        #endif
       ) {
        return true;  // done
    }
    return false;  // not done yet
}

