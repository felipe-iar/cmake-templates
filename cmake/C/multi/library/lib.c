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
#if !defined(NDEBUG)
  return GetVersion();
#else
#warning lib_version() has been disabled for this build configuration.
#endif
}
