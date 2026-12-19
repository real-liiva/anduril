// fsm-wdt.h: WDT (Watch Dog Timer) functions for SpaghettiMonster.
// Copyright (C) 2017-2023 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#define TICKS_PER_SECOND 62

//void WDT_on();
//inline void WDT_off();
#define WDT_on    mcu_wdt_active
#define WDT_slow  mcu_wdt_standby
#define WDT_off   mcu_wdt_stop



#ifdef WDT_ISR_IN_ASM // on t85

#define WDT_FLAG_BIT 0 //in GPIOR0

#define WDT_FLAG_CLEAR() (GPIOR0 &= ~(1 << WDT_FLAG_BIT))
// flag only gets set in ASM
#define irq_wdt (GPIOR0 & (1 << WDT_FLAG_BIT)) //for if (irq_wdt)

#else
volatile uint8_t irq_wdt = 0;  // WDT interrupt happened?
#define WDT_FLAG_CLEAR() (irq_wdt = 0)
#define WDT_FLAG_SET() (irq_wdt = 1)
#endif

#ifdef TICK_DURING_STANDBY
  #if defined(USE_AUX1_LED) || defined(USE_AUXRGB_LEDS)
  // measure battery charge while asleep
  #define USE_SLEEP_LVP
  #endif
#endif

