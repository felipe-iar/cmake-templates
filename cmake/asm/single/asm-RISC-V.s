/**
  ******************************************************************************
  * @file    asm-RISC-V.s
  * @brief   Generic RISC-V application template
  ******************************************************************************
  */
        MODULE  main

        PUBLIC  main                    ; make the main label visible
                                        ; outside this module

        PUBLIC  __iar_program_start
        PUBLIC  __iar_cstart_init_gp    ; Need to provide this so we don't include cstartup.o
        PUBLIC  __iar_cstart_init_uitb  ; If you use CoDense you will need to set-up the
                                        ; CoDense jump table.

        EXTERN  __iar_static_base$$GPREL

        SECTION CSTACK:DATA:NOROOT(4)

        // The linker configuration files place the segment .cstartup
        // first in memory.
        SECTION `.cstartup`:CODE(2)
        CODE
__iar_program_start:
__iar_cstart_init_gp:
__iar_cstart_init_uitb:
        .option push
        .option norelax
        la      gp, __iar_static_base$$GPREL
        .option pop

        la      a0, SFE(CSTACK)
        andi    sp, a0, -16

main:   // DO SOMETHING HERE

        // Endless loop
        j $

        END
