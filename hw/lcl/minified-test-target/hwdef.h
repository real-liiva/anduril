#pragma once

#define HWDEF_C  lcl/minified-test-target/hwdef.c

#define NUM_CHANNEL_MODES 1
enum channel_modes_e {
    CM_MAIN = 0
};

#define DEFAULT_CHANNEL_MODE  CM_MAIN

// right-most bit first, modes are in fedcba9876543210 order
#define CHANNEL_MODES_ENABLED  0b00000001

#define PWM_BITS      8       // attiny85 only supports up to 8 bits
#define PWM_GET       PWM_GET8
#define PWM_DATATYPE  uint8_t
#define PWM1_DATATYPE uint8_t   // 1x7135 ramp

#define PWM_TOP_INIT  255    // highest value used in top half of ramp

#define FAST 0xA3           // fast PWM both channels
#define PHASE 0xA1          // phase-correct PWM both channels

#define ADC_PRSCL   0x07    // clk/128

// DD FET channel
#ifndef CH1_PIN
#define CH1_PIN  PB1        // pin 6, FET PWM
#define CH1_PWM  OCR0B      // OCR0B is the output compare register for PB1
#endif

// e-switch
#ifndef SWITCH_PIN
#define SWITCH_PIN   PB3    // pin 2
#define SWITCH_PCINT PCINT3 // pin 2 pin change interrupt
#endif

inline void hwdef_setup() {
    // configure PWM channel
    DDRB = (1 << CH1_PIN);

    TCCR0B = 0x01; // pre-scaler for timer (1 => 1, 2 => 8, 3 => 64...)
    TCCR0A = PHASE;

    // configure e-switch
    PORTB = (1 << SWITCH_PIN);  // e-switch is the only input
    PCMSK = (1 << SWITCH_PIN);  // pin change interrupt uses this pin
}


#define LAYOUT_DEFINED
