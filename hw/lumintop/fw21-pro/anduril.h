#pragma once

// Same as an FW3A, but with much higher peak FET output
#include "lumintop/fw3a/anduril.h"

#undef HWDEF_H
#define HWDEF_H  lumintop/fw21-pro/hwdef.h

#undef GEAR1_TOP
#undef GEAR2_TOP
#undef  GEAR1_LEVELS
#undef  GEAR2_LEVELS
#undef  GEAR3_LEVELS


#define GEAR1_LEVELS 1,2,3,4,5,7,9,12,14,18,21,25,30,35,40,46,53,60,68,77,86,96,107,118,131,144,158,173,188,205,223,241
#define GEAR2_LEVELS 2,6,10,14,18,22,27,32,37,42,48,54,60,66,72,79,86,93,101,108,116,125,133,142,151,161,171,181,191,202,213,224,236,248
#define GEAR3_LEVELS 2,3,4,5,7,8,9,11,12,14,15,17,18,20,22,23,25,27,29,30,32,34,36,38,40,42,45,47,49,51,54,56,59,61,64,66,69,71,74,77,80,83,86,89,92,95,98,101,104,107,111,114,118,121,125,128,132,136,140,143,147,151,155,160,164,168,172,177,181,185,190,195,199,204,209,214,219,224,229,234,239,244,250,255

#define GEAR1_TOP           32
#define GEAR2_TOP           66

#define TURBO_TEMP_EXTRA 5

#define DEFAULT_2C_STYLE 1

//Uncomment if RPP diode is bypassed
#ifdef VOLTAGE_FUDGE_FACTOR
#undef VOLTAGE_FUDGE_FACTOR 
#endif
#define VOLTAGE_FUDGE_FACTOR 2 //At least my unit still has some measurement voltage offset even without the diode

//#undef USE_TACTICAL_MODE
//#undef VOLTAGE_CRITICAL


