// FW3A-DR config options for Anduril
// Copyright (C) 2018-2026 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "lumintop/fw3a/anduril.h"

#undef  GEAR3_LEVELS
#define GEAR3_LEVELS  8, 13, 19, 25, 30, 36, 42, 48, 54, 61, 67, 73, 80, 86, 93,100,107,114,120,128

#undef TURBO_IS_FET_ONLY

#define TURBO_TEMP_EXTRA 20 // The linear regulators and FET burn off a *lot* of heat internally when driving deep red emitters, raising the driver temperature considerably above host and MCPCB/emitter temp. thermal limit + TURBO_TEMP_EXTRA is internally clamped to 71c anyway, and the 85c emergency stop should protect driver hardware from catastrophic failure

// Too big
//#undef USE_RAMP_AFTER_MOON_CONFIG