#!/usr/bin/env bash
# Anduril / FSM build script
# Copyright (C) 2014-2023 Selene ToyKeeper
# SPDX-License-Identifier: GPL-3.0-or-later

# Instead of using a Makefile, since most of the firmwares here build in the
# same exact way, here's a script to do the same thing

if [ 0 = "$#" ]; then
  echo "Usage: build.sh TARGET USER"
  echo "Example: build.sh hw/hank/emisar-d4/anduril.h users/myuser"
  echo "(but USER isn't implemented yet)"
  exit
fi

# repo root dir
BASEDIR=$(dirname "$(dirname "$0")")

TARGET="$1" ; shift
ARGS="$*"
UI=$(basename "$TARGET" .h)
MODEL=$(dirname "$TARGET")
PROGRAM="ui/$UI/$UI"

# figure out the model number
MODEL_NUMBER=$(head -1 "$MODEL/model" | sed 'y/abcdefABCDEF/:;<=>?:;<=>?/')

# figure out the MCU type and set some vars
eval "$( bin/detect-mcu.sh "$TARGET" )"

# only on T85 for now, minimum startup code
ASSEMBLY_ROUTINE="arch/$MCUNAME"

# detect and enable a relevant Atmel DFP
DFPBASE="${BASEDIR}/arch/dfp"
[ -n "$ANDURIL_DFP_PATH" ] && DFPBASE="$ANDURIL_DFP_PATH"
if [[ $MCUNAME =~ "attiny1616" ]]; then
  DFPPATH="${DFPBASE}/attiny1616"
elif [[ $MCUNAME =~ "attiny" ]]; then
  DFPPATH="${DFPBASE}/attiny"
elif [[ $MCUNAME =~ "avr" && $MCUNAME =~ "dd" ]]; then
  DFPPATH="${DFPBASE}/avrdd"
else
  echo "Unrecognized MCU type: '$MCUNAME'"
  exit 1
fi
# skip verification because newer avr-libc doesn't need DFPs,
# so the DFP shouldn't be mandatory
## ensure the DFP files exist
#if [ ! -d "$DFPPATH" ]; then
#  echo "Atmel DFP files not found: '$DFPPATH'"
#  echo "Install DFP files with './make dfp'"
#  exit 1
#fi

export CC=avr-gcc
export CPP=avr-cpp
export OBJCOPY=avr-objcopy
export DFPFLAGS="-B $DFPPATH/gcc/dev/$MCUNAME/ -I $DFPPATH/include/"
# TODO: include $user/ first so it can override other stuff
INCLUDES="-I .build -I ui -I hw -I. -I.. -I../.. -I../../.."
export CFLAGS="  -Wall -Wno-array-bounds -g -Os -mmcu=$MCUNAME -c -std=gnu99 -fgnu89-inline -fwhole-program -fno-inline-small-functions -fno-split-wide-types -fno-jump-tables $MCUFLAGS $INCLUDES -fshort-enums $DFPFLAGS"
export CPPFLAGS="-Wall -Wno-array-bounds -g -Os -mmcu=$MCUNAME -C -std=gnu99 -fgnu89-inline -fwhole-program -fno-inline-small-functions -fno-split-wide-types -fno-jump-tables $MCUFLAGS $INCLUDES -fshort-enums $DFPFLAGS"

if [[ $MCUNAME =~ "attiny85" ]]; then
# Should probably make a better way to set per-mcu flags
export OFLAGS="-Wall -g -Os -mmcu=$MCUNAME -mrelax -nostartfiles $DFPFLAGS"
else
export OFLAGS="-Wall -g -Os -mmcu=$MCUNAME -mrelax $DFPFLAGS"
fi

export LDFLAGS="-fgnu89-inline"
export OBJCOPYFLAGS='--set-section-flags=.eeprom=alloc,load --change-section-lma .eeprom=0 --no-change-warnings -O ihex --remove-section .fuse'
export OBJS=$PROGRAM.o

OTHERFLAGS="-DCFG_H=$TARGET -DMODEL_NUMBER=\"$MODEL_NUMBER\" $ARGS"

function run () {
  #echo "$1" ; shift
  #echo "$*"
  $* || exit 1
}

run "$CPP" "$OTHERFLAGS" "$CPPFLAGS" -o foo.cpp "$PROGRAM.c"
grep -a -E -v '^#|^$' foo.cpp > "$PROGRAM.cpp" ; rm foo.cpp
run "$CC" "$OTHERFLAGS" "$CFLAGS" -o "$PROGRAM.o" -c "$PROGRAM.c"

if [[ $MCUNAME =~ "attiny85" ]]; then
run "$CC" "$OTHERFLAGS" "$CFLAGS" -o "$ASSEMBLY_ROUTINE.o" -c "$ASSEMBLY_ROUTINE.S"
run "$CC" "$OFLAGS" "$LDFLAGS" -o "$PROGRAM.elf" "$PROGRAM.o" "$ASSEMBLY_ROUTINE.o"
else
run "$CC" "$OFLAGS" "$LDFLAGS" -o "$PROGRAM.elf" "$PROGRAM.o"
fi

run "$OBJCOPY" "$OBJCOPYFLAGS" "$PROGRAM.elf" "$PROGRAM.hex"
# deprecated
#run avr-size -C --mcu=$MCUNAME $PROGRAM.elf | grep Full
run avr-objdump -Pmem-usage "$PROGRAM".elf | grep -E 'Full|Device' | sed 's/^/  /;'
