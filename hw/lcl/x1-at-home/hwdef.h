// hardware definitions for S21E boost

#pragma once

/*  Simon's "we have Lume X1 at home"

    Boost Driver with Some Dynamic Range, RGB Aux.

    The following pins are invariant (20 QFN package 3x3 0.4mm BSC)
    - PD6 / PP11 - DAC OUT
    - PF6 / PP15 - nRST
    - PF7 / PP16 - UPDI
    - xx  / PP13 - VDD (read voltage from VDD, PFET RPP, no voltage drop)
    - xx  / PP8  - VDDIO2
    - xx  / PP14 - GND

    Used Pins
    - PC1 / PP5  - Enable for Boost, Amplifier
    - PD4 / PP9  - E-Switch
    
    - PD6 / PP11 - DAC Out
    - PA1 / PP18 - AUX R LED
    - PA2 / PP19 - AUX G LED
    - PA3 / PP20 - AUX B LED
*/

#define HWDEF_C   lcl/x1-at-home/hwdef.c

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

// Boost and Amplifier Enable (PD5)
#define BST_ENABLE_PIN   PIN5_bp
#define BST_ENABLE_PORT  PORTD_OUT
#define BST_ON_DELAY 8  // ms delay turning on the led after enable

// this light has RGB aux LEDs in the switch

#define USE_AUXRGB_LEDS

// aux RGB passive
#define AUXRGB_R_PORT  PORTA
#define AUXRGB_R_PIN   PIN1_bp
#define AUXRGB_G_PORT  PORTA
#define AUXRGB_G_PIN   PIN2_bp
#define AUXRGB_B_PORT  PORTA
#define AUXRGB_B_PIN   PIN3_bp

// aux RGB PWM
#define RGB_BITS  8
#define CH_R_PIN  PA1
#define CH_R_PWM  TCA0.SPLIT.LCMP1
#define CH_G_PIN  PA2
#define CH_G_PWM  TCA0.SPLIT.LCMP2
#define CH_B_PIN  PA3
#define CH_B_PWM  TCA0.SPLIT.HCMP0

//#define PWM_RGB_TOP       TCA0.SINGLE.PERBUF
#define PWM_RGB_TOP_INIT  255

// // button LED
// #define USE_AUX1_LED
// #define AUX1_LED_PIN   PIN4_bp
// #define AUX1_LED_PORT  PORTA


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
#define VOLTAGE_SLOPE   1014  // default = 1024, higher = higher voltage
#define VOLTAGE_OFFSET  0     // 0 cV

//***************************************
//**          HARDWARE INIT            **
//***************************************

inline void hwdef_setup() {

    // TODO: for this DAC controlled-light, try to decrease the clock speed
    // to reduce overall system power
    mcu_clock_speed();

    // set output pins
    VPORTA.DIR = PIN1_bm | PIN2_bm | PIN3_bm;  // aux RGB
//                 PIN4_bm  // aux button LED

    VPORTD.DIR = PIN5_bm | PIN6_bm;  // DAC out, boost enable

    // now set pullups on input pins, and unused pins (reduce power)
    PORTA.PIN0CTRL = PORT_PULLUPEN_bm;  // FET (unused)
    //PORTA.PIN1CTRL = PORT_PULLUPEN_bm;  // AUX R
    //PORTA.PIN2CTRL = PORT_PULLUPEN_bm;  // AUX G
    //PORTA.PIN3CTRL = PORT_PULLUPEN_bm;  // AUX B
    PORTA.PIN4CTRL = PORT_PULLUPEN_bm;  // AUX SW
    PORTA.PIN5CTRL = PORT_PULLUPEN_bm;  // none
    PORTA.PIN6CTRL = PORT_PULLUPEN_bm;  // none
    PORTA.PIN7CTRL = PORT_PULLUPEN_bm;  // none

    PORTC.PIN1CTRL = PORT_PULLUPEN_bm;  // none
    PORTC.PIN2CTRL = PORT_PULLUPEN_bm;  // none
    PORTC.PIN3CTRL = PORT_PULLUPEN_bm;  // none

    PORTD.PIN4CTRL = PORT_PULLUPEN_bm;  // ESW
    //PORTD.PIN5CTRL = PORT_PULLUPEN_bm;  // boost enable
    //PORTD.PIN6CTRL = PORT_PULLUPEN_bm;  // DAC OUT
    PORTD.PIN7CTRL = PORT_PULLUPEN_bm;  // PWR BNK ENABLE

    // clear some pins we don't need for now or want to initialize as low
    PORTC_OUT &= ~(1 << PIN1_bp);   // none
    PORTC_OUT &= ~(1 << PIN2_bp);   // none
    PORTD_OUT &= ~(1 << PIN7_bp);   // PWR BNK ENABLE
    PORTD_OUT &= ~(1 << PIN5_bp);   // ENABLE

    // e-switch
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

    // TCA/TCB/TCD aren't used at boot time, so turn them off
    TCA0.SINGLE.CTRLA = 0;
    TCB0.CTRLA = 0;
    TCB1.CTRLA = 0;
    TCD0.CTRLA = 0;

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

