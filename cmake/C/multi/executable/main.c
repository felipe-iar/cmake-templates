/**
 * @file   main.c
 * @brief  Generic application template
 */

#include <stdbool.h>
#include <stdio.h>
#include "lib.h"

/**
 * @brief  The main function.
 * @param  None.
 * @retval None.
 */
int main(void)
{
#if !defined(NDEBUG)
  printf("Welcome!\nYou are now using the %s!\n", __VERSION__);
  printf("Application library version: %d\n", lib_version());
#endif

  while(true)
  {
    lib_counter();
  }
}
