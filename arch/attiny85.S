#include <avr/io.h>

// Bare minimum startup code

// WARNING: EVERYTHING BREAKS IF: interrupt vectors __vector_1, 3, 4, 6 or 7 are tripped, or if either .data or .bss is larger than 255 bytes

#ifndef __vector_5
#define __vector_5 0x0000 // On lights without DSM
#endif

.section .vectors, "ax", @progbits
    .global __vectors
    __vectors:
    clr r1 // reset (this must be making some AVR engineer roll over in the grave)
    rjmp __init // INT0 must stay unused, this falls through from reset
    sbi _SFR_IO_ADDR(GPIOR0), 1 //PCINT0_vect, set the flag
    reti //return from setting PCINT0 flag, TIMER1_COMPA vector MUST STAY UNUSED
    rjmp 0x0000 //TIMER1_OVF, unused by anduril and too small of a gap to put useful code into 
    rjmp __vector_5 //TIMER0_OVF, used for DSM by the LT1
    rjmp 0x0000
    rjmp 0x0000
    rjmp __vector_8 //ADC_vect
    rjmp 0x0000
    rjmp 0x0000
    rjmp 0x0000
    sbi _SFR_IO_ADDR(GPIOR0), 0 //WDT_vect, set the flag
    reti // Return from setting WDT flag, USI_START vector MUST STAY UNUSED


.section .init0,"ax",@progbits
    __init:

// These routines break if either .data or .bss is bigger than 255 bytes, anduril on T85 is not close to that limit
.section .init4,"ax",@progbits
	.global __do_copy_data
__do_copy_data:
    ldi	r26, lo8(__data_start) 
	ldi	r27, hi8(__data_start)
	ldi	r30, lo8(__data_load_start)
	ldi	r31, hi8(__data_load_start)
.L__do_copy_data_loop:
	lpm	r0, Z+
	st	X+, r0
	cpi	r26, lo8(__data_end)
	brne	.L__do_copy_data_loop

.section .init4,"ax",@progbits
	.global __do_clear_bss
__do_clear_bss:
	//ldi	r26, lo8(__bss_start) //.bss starts right where data ends
	//ldi	r27, hi8(__bss_start)
.do_clear_bss_loop:
	st	X+, r1
	cpi	r26, lo8(__bss_end)
	brne	.do_clear_bss_loop

.section .init9,"ax",@progbits
    rjmp main
    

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