// Hank-Lume-N1 config options for Anduril
// Copyright (C) 2019-2026 Selene ToyKeeper, Loneoceans
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "hank/lume-n1/24A/anduril.h"

// Lume-N1 Saturation Fusion

// only gears 3 and 4 need to be changed, and the split point between
#undef PWM1_LEVELS_HIGH
#undef PWM2_LEVELS_HIGH
#undef PWM1_LEVELS_TURBO
#undef PWM2_LEVELS_TURBO
#undef LED_FUSION_LEVEL_MIN

// highest power: linear 1316/2500 (52.64%) (100% = 60.8 A?)
#define LED_FUSION_LEVEL_MIN      111

// levels 51 to 110:
//   ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( ./bin/level_calc.py 9 1 60 7135 26 30 1700 --pwm 2500 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_HIGH \
          25,  29,  34,  38,  43,  49,  54,  61,  68,  75,  82,  91, 100, 109, 119, 130, 142, 154, 167, 182, 197, 213, 230, 248, 268, 289, 311, 334, 359, 386, 414, 444, 476, 509, 545, 583, 623, 665, 710, 757, 808, 861, 917, 976, \
         425, 452, 480, 510, 542, 575, 610, 648, 687, 727, 771, 816, 864, 914, 967,1023
#define PWM2_LEVELS_HIGH \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

// levels 111 to 150:
//   ./bin/level_calc.py 7 1 40 7135 270 1700 9216 --pwm 1316
#define PWM1_LEVELS_TURBO \
         269, 294, 321, 348, 377, 407, 438, 470, 504, 539, 575, 613, 652, 693, 736, 780, 826, 873, 923, 974, \
         420, 443, 466, 491, 516, 542, 569, 597, 626, 657, 688, 720, 754, 788, 824, 861, 899, 939, 980,1023

#define PWM2_LEVELS_TURBO \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

