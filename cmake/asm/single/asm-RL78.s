/**
  ******************************************************************************
  * @file    asm-RL78.s
  * @brief   Generic Renesas RL78 application template
  ******************************************************************************
  */

        NAME    main                 ; Label this program
        PUBLIC  main
        PUBLIC  __iar_program_start

        SECTION    CSTACK:DATA(1)

        SECTION  .intvec:CODE:ROOT(1)
        DATA16                       ; Set disassembler to 16-bit data
        DC16    __iar_program_start  ; Reset vector

        SECTION    .text:CODE:ROOT(0)
__iar_program_start:
        CODE                         ; Set disassembler to code
        MOVW    SP, #LWRD(sfe(CSTACK))
main:        

        STOP                         ; End of program
        NOP

        END    

