/**
  ******************************************************************************
  * @file    main.c
  * @brief   Generic application template
  ******************************************************************************
  */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/**
  * @brief  Function description.
  * @param  Function parameters description.
  * @retval Return value description.
  */
int main(void)
{
  static uint_fast32_t counter = 0;

#if !defined(NDEBUG)
  printf("Welcome!\nYou are now using the %s!\n", __VERSION__);
#endif

  while(true)
  {
    ++counter;
  }
}
