// Hank Intl-Outdoor Emisar/Noctigon Lume-X1 (48W) config options for Anduril
// Copyright (C) 2026 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "hank/lume-x1/anduril.h"

#undef PWM1_LEVELS_HIGH
#undef PWM2_LEVELS_HIGH

// levels 51 to 150:
//   ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( ./bin/level_calc.py 9 1 100 7135 27 30 1700 --pwm 2500 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_HIGH \
          26,  29,  31,  34,  36,  39,  42,  45,  49,  52,  55,  59,  63,  67,  71,  75,  80,  85,  89,  95, 100, 105, 111, 117, 123, 130, 137, 144, 151, 159, 167, 175, 184, 192, 202, 211, 221, 232, 243, 254, 266, 278, 290, 303, 317, 331, 345, 360, 376, 392, 409, 426, 444, 463, 482, 502, 523, 545, 567, 590, 613, 638, 664, 690, 717, 745, 774, 805, 836, 868, 901, 935, 971,1008, \
         428, 443, 460, 477, 495, 513, 532, 551, 571, 592, 613, 635, 657, 681, 705, 730, 755, 781, 808, 836, 865, 895, 925, 957, 989,1023
#define PWM2_LEVELS_HIGH \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25


#define TURBO_TEMP_EXTRA 1 // do a bit of spicy turbo