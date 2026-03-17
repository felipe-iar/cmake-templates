/**
  ******************************************************************************
  * @file    asm-RH850.s
  * @brief   Generic Renesas RH850 application template
  ******************************************************************************
  */

        NAME            main ; Label this program
        PUBLIC          main
        PUBLIC          __iar_program_start

        ; The following stack section names are compatible
        ; with the debugger.

        SECTION         CSTACK:DATA:ROOT(2)     ; Single core
;        SECTION         CSTACK1:DATA:ROOT(2)    ; G3 multi-core
;        SECTION         CSTACK0:DATA:ROOT(2)    ; G4 multi-core

        SECTION         .reset:CODE:ROOT(2)

__iar_reset_vector:
        JR              F:__iar_program_start ; Reset vector

        SECTION         .text:CODE:NOROOT(1)

__iar_program_start:
        MOV             SFE CSTACK, SP
main:   NOP
        HALT            ; End of program      

        END
