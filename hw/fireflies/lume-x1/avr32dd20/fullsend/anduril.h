// Fireflies Lume-X1 config options for Anduril
// Copyright (C) 2018-2026 Selene ToyKeeper, Loneoceans
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// same as parent model but different power limit

// !!!! WARNING !!!!
// This firmware can cause HARDWARE DAMAGE!!!!
// NEVER flash on Z1 Artemis, X1S Pharos, L50 Sol, X1Q Core, or any other single 5050 emitter light
// Reccomended ONLY for use in X4 Stellar, E04 Surge (lume X1 version), L60-Mu, X4Q Comet
// If you decide to ignore this warning, make sure the emitter can handle at LEAST 7.2 amps (6v) or 3.6 amps (12v)
// Use only high drain tabless cells
// May the gods of light and emergency stop have mercy upon your soul

#include "fireflies/lume-x1/avr32dd20/anduril.h"

#undef PWM1_LEVELS
#undef PWM2_LEVELS
// levels 1 to 5:
//   ./bin/level_calc.py 5.2 1 5 7135 100 0.01 0.1 --pwm 2500
//   (with the last 2 values divided to fit)
// levels 6 to 150:
//   ./bin/dac-scale.py $( ./bin/level_calc.py 5.3 1 145 7135 17 0.2 3000 --pwm 240000 | grep PWM1 | cut -d : -f 2- )
// top level for each "gear": 3 5 / 39 50 / 123 150
#define PWM1_LEVELS \
         100, 359, 790, 588,1023, \
          16,  20,  23,  28,  33,  38,  45,  53,  61,  70,  81,  93, 106, 121, 137, 156, 176, 198, 222, 249, 278, 310, 345, 384, 425, 470, 519, 572, 629, 691, 757, 829, 906, 989, \
         441, 480, 522, 566, 614, 665, 719, 777, 839, 904, 973, \
          26,  28,  30,  32,  35,  37,  40,  43,  46,  49,  52,  56,  59,  63,  67,  71,  76,  80,  85,  90,  96, 101, 107, 113, 120, 126, 133, 141, 148, 156, 165, 173, 182, 192, 201, 212, 222, 233, 245, 257, 269, 282, 295, 309, 324, 339, 354, 370, 387, 404, 422, 441, 460, 480, 500, 521, 543, 566, 590, 614, 639, 665, 692, 719, 748, 777, 807, 839, 871, 904, 938, 974,1010, \
         429, 445, 461, 478, 495, 513, 531, 550, 569, 589, 609, 630, 652, 674, 697, 720, 744, 769, 794, 820, 847, 874, 903, 931, 961, 991,1023
#define PWM2_LEVELS \
         V10, V10, V10, V25, V25, \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25


// same as base ramp
// (no #undef, because I want an error if it doesn't match)
#define LED_PATH1_PIN_LEVEL_MIN   1
#define LED_PATH2_PIN_LEVEL_MIN   6
#define LED_PATH3_PIN_LEVEL_MIN  51
#define MAX_1x7135     50

#define TURBO_TEMP_EXTRA 1 // do a bit of spicy turbo
