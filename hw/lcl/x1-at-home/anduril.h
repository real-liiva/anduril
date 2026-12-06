// Convoy S21E boost driver config options for Anduril

#pragma once

#define HWDEF_H  lcl/x1-at-home/hwdef.h



//***************************************
//**    RAMP TABLE AND OPERATIONS      **
//***************************************

#define RAMP_SIZE 150

// Contrast ratio on the s21e driver is ~2000:1
// ./bin/dac-scale-edr.py $( ./bin/level_calc.py 5.5 1 150 7135 1 1 1850 --pwm 2500 | grep PWM1 | cut -d : -f 2- )
// this is approximated for 5 amps on a 3000k sft70
// top level for each "gear": 120 150
#define PWM1_LEVELS \
           0,   0,   1,   1,   1,   1,   1,   2,   2,   2,   3,   3,   3,   4,   4,   5,   5,   6,   6,   7,   8,   8,   9,  10,  11,  11,  12,  13,  14,  15,  16,  18,  19,  20,  22,  23,  25,  26,  28,  30,  32,  34,  36,  38,  41,  43,  46,  48,  51,  54,  57,  61,  64,  67,  71,  75,  79,  83,  88,  92,  97, 102, 107, 112, 118, 124, 130, 136, 143, 149, 156, 164, 171, 179, 187, 196, 204, 213, 223, 232, 243, 253, 264, 275, 286, 298, 311, 323, 336, 350, 364, 379, 394, 409, 425, 441, 458, 476, 494, 512, 531, 551, 571, 592, 614, 636, 659, 682, 706, 731, 757, 783, 810, 838, 866, 896, 926, 957, 988,1021, \
         432, 446, 460, 475, 490, 506, 522, 538, 555, 572, 590, 608, 627, 646, 666, 686, 706, 727, 749, 771, 793, 817, 840, 865, 890, 915, 941, 967, 995,1023
#define PWM2_LEVELS \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25
#define MAX_1x7135           120
// RGB aux ramp
// ./bin/level_calc.py 1.6 1 150 7135 2 0.01 60 --pwm 255
#define PWM3_LEVELS \
        2,2,3,3,3,4,4,5,5,6,6,7,7,8,9,9,10,11,12,12,13,14,15,16,17,18,19,19,20,21,22,24,25,26,27,28,29,30,31,33,34,35,36,38,39,40,42,43,44,46,47,48,50,51,53,54,56,57,59,60,62,63,65,67,68,70,72,73,75,77,78,80,82,84,85,87,89,91,93,94,96,98,100,102,104,106,108,110,112,114,116,118,120,122,124,126,128,130,132,134,136,138,140,143,145,147,149,151,154,156,158,160,163,165,167,170,172,174,177,179,181,184,186,188,191,193,196,198,201,203,206,208,211,213,216,218,221,223,226,228,231,234,236,239,242,244,247,250,252,255

#define DEFAULT_JUMP_START_LEVEL 16

#define HALFSPEED_LEVEL     20
#define QUARTERSPEED_LEVEL  10

#define DEFAULT_LEVEL  50

#define RAMP_SMOOTH_FLOOR    1
#define RAMP_SMOOTH_CEIL     150

#define RAMP_DISCRETE_FLOOR  10
#define RAMP_DISCRETE_CEIL   150
#define RAMP_DISCRETE_STEPS  7


#define SIMPLE_UI_FLOOR      10
#define SIMPLE_UI_CEIL       120      
#define SIMPLE_UI_STEPS      5

// don't blink mid-ramp
#ifdef BLINK_AT_RAMP_MIDDLE
#undef BLINK_AT_RAMP_MIDDLE
#endif

//***************************************
//**       THERMAL SETTINGS            **
//***************************************

// stop panicking at 6W (not sure of this numbers yet since it depends on the host..)
#define THERM_FASTER_LEVEL  100  // about 6W
#define MIN_THERM_STEPDOWN  60   // similar to single amc7135 in a 3V light

//***************************************
//**          USER INTERFACE           **
//***************************************

#define BLINK_BRIGHTNESS 30
#define BLINK_ONCE_TIME 15

//***************************************
//**       AUX LEDs and MISC           **
//***************************************

// this light has three aux LED channels: R, G, B

#define USE_SMOOTH_POVD

#define USE_AUX_THRESHOLD_CONFIG
// RGB button
#define USE_AUXRGB_LEDS_WHILE_ON  5

// show each channel while it scroll by in the menu
#define USE_CONFIG_COLORS

// blink numbers on the main LEDs by default (but allow user to change it)
#define DEFAULT_BLINK_CHANNEL  CM_MAIN


// Misc

#define PARTY_STROBE_ONTIME 1  // slow down party strobe
#define STROBE_OFF_LEVEL 1  // keep the regulator chip on between pulses

// smoother candle mode with bigger oscillations
#define CANDLE_AMPLITUDE 30  // default 25

// avr32dd20 has enough space to smooth out voltage readings
#define USE_VOLTAGE_LOWPASS

// enable long-blink as negative sign
#define USE_LONG_BLINK_FOR_NEGATIVE_SIGN

