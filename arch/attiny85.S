#include <avr/io.h>

// Bare minimum startup code
.section .vectors, "ax", @progbits
    .global __vectors
    __vectors:
    rjmp __init //reset
    rjmp 0x0000
    rjmp __vector_2 //PCINT0_vect
    rjmp 0x0000
    rjmp 0x0000
    rjmp 0x0000
    rjmp 0x0000
    rjmp 0x0000
    rjmp __vector_8 //ADC_vect
    rjmp 0x0000
    rjmp 0x0000
    rjmp 0x0000
    rjmp __vector_12 //WDT_vect

.section .init0,"ax",@progbits
    __init:
.section .init2,"ax",@progbits
    clr r1
.section .init9,"ax",@progbits
    rjmp main //the init sections between 0 and 9 get magically filled in from... somewhere.

    

.section .note.gnu.avr.deviceinfo, "", @note //only needed for the avr-objdump output
    .long 4              ; name size ("AVR\0")
    .long 2f - 1f        ; descriptor size
    .long 1              ; note type
    .asciz "AVR"
    .balign 4
1:  .long 0              ; flash start
    .long 0x2000         ; flash size
    .long 0x60           ; RAM start
    .long 0x200          ; RAM size
    .long 0              ; EEPROM start
    .long 0x200          ; EEPROM size
    .long 8              ; string offset table size
    .long 1              ; offset of device name in string table
    .byte 0
    .asciz "attiny85"
    .byte 0
2:  .balign 4