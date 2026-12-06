// Hank-Lume-N1 config options for Anduril
// Copyright (C) 2019-2026 Selene ToyKeeper, Loneoceans
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "hank/lume-n1/fullsend/anduril.h"

#undef TURBO_TEMP_EXTRA
#define TURBO_TEMP_EXTRA 1 //smaller clone N1s can blow right past the 85c emergency stop while ramping down from turbo