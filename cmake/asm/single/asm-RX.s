/**
  ******************************************************************************
  * @file    asm-RX.s
  * @brief   Generic Renesas RX application template
  ******************************************************************************
  */
        NAME    main
        RTMODEL "__double_size", "32"
        RTMODEL "__int_size", "32"

#if __CORE__ == 1
        RTMODEL "__core", "1"
#endif
#if __CORE__ == 2
        RTMODEL "__core", "2"
#endif
#if __CORE__ == 3
        RTMODEL "__core", "3"
#endif

        PUBLIC  main
        public  __iar_program_start
        PUBLIC  __iar_reset_vector

        SECTION .resetvect:CONST:ROOT
        data
__iar_reset_vector:
        DC32    __iar_program_start

        SECTION __DEFAULT_CODE_SECTION__:CODE:ROOT(2)
        code
__iar_program_start:
main    NOP
        BRA main
        NOP
        end
