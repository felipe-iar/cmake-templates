/**
  ******************************************************************************
  * @file    main.c
  * @brief   Generic application template
  ******************************************************************************
  */

#include <stdbool.h>
#include <stdio.h>
#include "lib.h"

/**
  * @brief  Function description.
  * @param  Function parameters description.
  * @retval Return value description.
  */
int main(void)
{
#if !defined(NDEBUG)
  printf("Welcome!\nYou are now using the %s!\n", __VERSION__);
  printf("Using user library version: %d\n", lib_version());
#endif

  while(true)
  {
    lib_counter();
  }
}
