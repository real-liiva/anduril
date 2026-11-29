// fsm-random.c: Random number generator for SpaghettiMonster.
// Copyright (C) 2017-2023 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#ifdef USE_PSEUDO_RAND
#ifdef USE_XORSHIFT_RNG
uint8_t pseudo_rand() { //smaller size but worse
    static uint16_t val = 0x9E37;

    //val += (uint16_t)0x9E37;

    val += *(uint8_t*)adc_raw; //the uint8_t type pun saves a few bytes while still adding entropy
    
    val ^= val << 7;
    val ^= val >> 9;
    val ^= val << 8;
    
    return (uint8_t)(val & 0xFF);
}
#else
uint8_t pseudo_rand() {
    static uint16_t offset = 1024;
    // loop from 1024 to 4095
    offset = ((offset + 1) & 0x0fff) | 0x0400;
    pseudo_rand_seed += 0b01010101;  // 85
    return pgm_read_byte(offset) + pseudo_rand_seed;
}
#endif
#endif

