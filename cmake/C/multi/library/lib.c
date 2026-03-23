/**
 * @file   lib.c
 * @brief  Generic library template
 */

#include <stdint.h>
#include "lib.h"
#include "version.h"

void lib_counter(void)
{
  static uint_fast32_t counter = 0;

  ++counter;
}

int lib_version(void)
{
  return VERSION;
}
