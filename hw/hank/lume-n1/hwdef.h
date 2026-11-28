// hardware definitions for hank-Lume-N1
// Copyright (C) 2017-2026 Selene ToyKeeper
//               2021-2024 loneoceans
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

//**************************************************
//**  HARDWARE DEFINITIONS FOR LUME-N1            **
//**************************************************

/*  Loneoceans Lume-N1

    Fusion Buck Driver with Ultra Dynamic Range, RGB, SW Aux

    The following pins are invariant (20 QFN package 3x3 0.4mm BSC)
    - PD6 / PP11 - DAC OUT
    - PF6 / PP15 - nRST
    - PF7 / PP16 - UPDI
    - xx  / PP13 - VDD (read voltage from VDD, PFET RPP, no voltage drop)
    - xx  / PP8  - VDDIO2
    - xx  / PP14 - GND

    Used Pins
    - PA0 / PP17 - FET via PWM (TCA0-WO0) - N/C for Lume X1
    - PA5 / PP2  - PATH3 - High Range
    - PA6 / PP3  - PATH2 - Low Range
    - PA7 / PP4  - PATH1 - Moon Range
    - PC1 / PP5  - Aux B LED (replaced with Adv Aux)
    - PC2 / PP6  - Aux G LED (replaced with Adv Aux)
    - PC3 / PP7  - Aux R LED (replaced with Adv Aux)
    - PD4 / PP9  - E-Switch 
    - PD5 / PP10 - Fusion EN
    - PD6 / PP11 - DAC Out 
    - PD7 / PP12 - Power Bank (NC for Hank Lume N1)
    - PA1 / PP18 - Aux SW LED
    - PA2 / PP19 - SDA
    - PA3 / PP20 - SCL
    - PA4 / PP1  - Buck EN
*/

#define HWDEF_C  hank/Lume-N1/hwdef.c

// allow using aux LEDs as extra channel modes
#include "fsm/chan-rgbaux.h"

// channel modes:
// * 0. main LEDs
// * 1+. aux RGB
#define NUM_CHANNEL_MODES   (2 + NUM_AUXRGB_CHANNEL_MODES)
enum channel_modes_e {
    CM_MAIN = 0,
    CM_HSV,
    AUXRGB_CM_ENUMS
};

#define DEFAULT_CHANNEL_MODE  CM_MAIN

// right-most bit first, modes are in fedcba9876543210 order
#define CHANNEL_MODES_ENABLED  0b0000000000000001
#define USE_CHANNEL_MODE_ARGS
#define CHANNEL_MODE_ARGS  0,0,AUXRGB_CM_ARGS
#define USE_CUSTOM_CHANNEL_3H_MODES
#define USE_CIRCULAR_TINT_3H
#define USE_HSV2RGB

//***************************************
//**       SET UP DAC AND PWM          **
//***************************************

// DAC max is 1023, Anduril is written for 255, so regulate at 4X speed
#undef  GRADUAL_ADJUST_SPEED
#define GRADUAL_ADJUST_SPEED  4

// DAC control
#define PWM_BITS      16        // 10-bit DAC
#define PWM_DATATYPE  uint16_t
#define PWM_DATATYPE2 uint32_t
#define PWM1_DATATYPE uint16_t  // main regulated ramp 10-bit
#define PWM1_GET(x)   PWM_GET16(pwm1_levels, x)
#define PWM2_DATATYPE uint8_t   // DAC Vref table (4/6 options)
#define PWM2_GET(x)   PWM_GET8(pwm2_levels, x)
#define PWM3_DATATYPE uint8_t   // aux RGB ramp
#define PWM3_GET(x)   PWM_GET8(pwm3_levels, x)

//***************************************
//**         PIN DEFINITIONS           **
//***************************************

// Buck and Amplifier Enable (PA4)
#define BCK_ENABLE_PIN   PIN4_bp
#define BCK_ENABLE_PORT  PORTA_OUT
#define BCK_ON_DELAY 4  // ms delay turning on the led after enable

// Fusion Enable (PD5)
#define FUSION_ENABLE_PIN   PIN5_bp
#define FUSION_ENABLE_PORT  PORTD_OUT
//#define FUSION_ON_DELAY 8  // ms delay turning on the led after enable

// Ultra Dynamic Range (UDR)
/*
    UDR makes use of the concept of multiple power paths.  3 are used in this
    design to achieve extremely low moonlight levels. This is combined with
    dynamic Vref for smoother brightness level transitions that would
    normally be limited by the 10-bit DAC resolution.

    Lume drivers uses the internal DAC to generate a reference voltage for
    a current-regulated amplifier which drives the LED. Each power path
    routes current through different sense resistors, allowing for improved
    current sense resolution especially at the low end. Using UDR, Lume-N1
    is capable of ultra-low firefly / moonlight levels with a dynamic range
    on the order of >10-50 million : 1.

    This is overkill, so it is recommended to start the ramp at around
    level 100 of 2500 on the firefly channel.  Below that is basically
    not visible to a human eye.  Mostly, it's useful for preventing preflash.
*/

// For UDR Path 1 (firefly mode) - PA7
#define LED_PATH1_PIN   PIN7_bm
#define LED_PATH1_PORT  PORTA_OUT

// For UDR Path 2 (low mode) - PA6
#define LED_PATH2_PIN   PIN6_bm
#define LED_PATH2_PORT  PORTA_OUT

// For UDR Path 3 (high mode) - PA5
#define LED_PATH3_PIN   PIN5_bm
#define LED_PATH3_PORT  PORTA_OUT

// DD FET
#define FET_PORT  PORTA
#define FET_PIN   PIN0_bp
// // DD FET with only 1 level needs special care in thermal regulation
// #define HWDEF_EV_TEMPERATURE_HIGH  hwdef_EV_temperature_high
// void hwdef_EV_temperature_high(int16_t howmuch);


// this light has RGB aux LEDs
// (and some builds tie these also to a RGB side button)
#define USE_AUXRGB_LEDS

// aw2016 dimmable RGB
#include "lib/aw2016/aw2016.h"

// which pin each color is connected to
#undef AW_R_CH
#undef AW_G_CH
#undef AW_B_CH
#define AW_R_CH  1
#define AW_G_CH  0
#define AW_B_CH  2


// button LED
#define USE_AUX1_LED
#define AUX1_LED_PIN   PIN1_bp
#define AUX1_LED_PORT  PORTA


// e-switch
#ifndef SWITCH_PIN   // PD4
#define SWITCH_PIN     PIN4_bp
#define SWITCH_PORT    VPORTD.IN
#define SWITCH_ISC_REG PORTD.PIN4CTRL
#define SWITCH_VECT    PORTD_PORT_vect
#define SWITCH_INTFLG  VPORTD.INTFLAGS
#endif

// calibrate the battery voltage sensor here
#undef VOLTAGE_SLOPE
#undef VOLTAGE_OFFSET
#define VOLTAGE_SLOPE   1024  // default = 1024, higher = higher voltage
#define VOLTAGE_OFFSET  0     // 0 cV


// Powerbank host enable (Hank N1 has no powerbank functionality, but it's still in loneoceans code)
#define POWERBANK_EN_PORT  PORTD_OUT
#define POWERBANK_EN_PIN   PIN7_bm
#define powerbank_is_in_host_mode  (POWERBANK_EN_PORT & POWERBANK_EN_PIN)
void set_powerbank_host_mode()  { POWERBANK_EN_PORT |=   POWERBANK_EN_PIN ; }
void set_powerbank_guest_mode() { POWERBANK_EN_PORT &= (~POWERBANK_EN_PIN); }


//***************************************
//**          HARDWARE INIT            **
//***************************************

inline void hwdef_setup() {

    // TODO: for this DAC controlled-light, try to decrease the clock speed
    // to reduce overall system power
    mcu_clock_speed();

    // set output pins
    VPORTA.DIR = PIN1_bm | //PIN2_bm | PIN3_bm | 
                 PIN4_bm | PIN5_bm | PIN6_bm | PIN7_bm;
    //VPORTC.DIR = PIN1_bm | PIN2_bm | PIN3_bm;
    VPORTD.DIR = PIN5_bm | PIN6_bm;// | PIN7_bm;

    // now set pullups on input pins, and unused pins (reduce power)
    PORTA.PIN0CTRL = PORT_PULLUPEN_bm;  // FET NC
    //PORTA.PIN1CTRL = PORT_PULLUPEN_bm;  // AUX SW
    PORTA.PIN2CTRL = PORT_PULLUPEN_bm;  // SDA
    PORTA.PIN3CTRL = PORT_PULLUPEN_bm;  // SCL
    //PORTA.PIN4CTRL = PORT_PULLUPEN_bm;  // BCK EN
    //PORTA.PIN5CTRL = PORT_PULLUPEN_bm;  // PATH3
    //PORTA.PIN6CTRL = PORT_PULLUPEN_bm;  // PATH2
    //PORTA.PIN7CTRL = PORT_PULLUPEN_bm;  // PATH1

    PORTC.PIN1CTRL = PORT_PULLUPEN_bm;  // AUX B (not used)
    PORTC.PIN2CTRL = PORT_PULLUPEN_bm;  // AUX G (not used)
    PORTC.PIN3CTRL = PORT_PULLUPEN_bm;  // AUX R (not used)

    //PORTD.PIN4CTRL = PORT_PULLUPEN_bm;  // ESW (external PULLUP)
    //PORTD.PIN5CTRL = PORT_PULLUPEN_bm;  // FUSION EN
    //PORTD.PIN6CTRL = PORT_PULLUPEN_bm;  // DAC OUT
    PORTD.PIN7CTRL = PORT_PULLUPEN_bm;  // PWR BNK ENABLE

    // clear some pins we don't need for now or want to initialize as low
    PORTA_OUT &= ~(1 << PIN4_bp);   // BCK ENABLE
    PORTA_OUT &= ~(1 << PIN1_bp);   // FUSION ENABLE
    //PORTD_OUT &= ~(1 << PIN7_bp);   // PWR BNK ENABLE

    //E-Switch (now uses external pullup)
    PORTD.DIRCLR = PIN4_bm; // set ESW as input pin
    PORTD.PIN4CTRL = PORT_ISC_BOTHEDGES_gc;

    // set up the DAC (used for the switching regulator)
    // https://www.microchip.com/en-us/product/avr32dd20
    // DAC ranges from 0V to (1023 * Vref) / 1024
    
    // Datasheet 34.3.1-2/2: input for DAC must be disabled
    PORTD.PIN6CTRL = PORT_ISC_INPUT_DISABLE_gc;
    //VREF.CTRLA |= VREF_DAC0REFSEL_2V5_gc; // also VREF_DAC0REFSEL_0V55_gc and VREF_DAC0REFSEL_1V1_gc and VREF_DAC0REFSEL_2V5_gc
    //VREF.CTRLB |= VREF_DAC0REFEN_bm;            // enable vref
    DAC_VREF = V10;
    DAC0.CTRLA = DAC_ENABLE_bm | DAC_OUTEN_bm;  // enable DAC
    DAC_LVL = 0;                                // lowest output during boot
    // TODO: instead of enabling the DAC at boot, pull pin down
    //       to generate a zero without spending power on the DAC
    //       (and do this in set_level_zero() too)


    #ifdef USE_POWERBANK_HOST_MODE
    // disable powerbank host mode at startup
    set_powerbank_guest_mode();
    #endif

    // init aw2016
    aw2016_hwdef_setup();

}


// set fuses, these carry over to the ELF file
// we need this for enabling BOD in Active Mode from the factory.
// settings can be verified / dumped from the ELF file using this
// command: avr-objdump -d -S -j .fuse anduril.elf
FUSES = {
    .WDTCFG  = FUSE_WDTCFG_DEFAULT,   // Watchdog Configuration

    // enable BOD (continuous) in active mode
    .BODCFG  = ACTIVE_ENABLE_gc,      // BOD Configuration

    .OSCCFG  = FUSE_OSCCFG_DEFAULT,   // Oscillator Configuration
    .SYSCFG0 = FUSE_SYSCFG0_DEFAULT,  // System Configuration 0

    // enable MVIO because VDDIO2 pin isn't connected
    // set startup time to 64ms to allow power to stabilize
    .SYSCFG1 = MVSYSCFG_DUAL_gc | SUT_64MS_gc,

    .CODESIZE = FUSE_CODESIZE_DEFAULT,
    .BOOTSIZE = FUSE_BOOTSIZE_DEFAULT,
};

#define LAYOUT_DEFINED

