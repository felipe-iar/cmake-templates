/**
 * @file   lib.cpp
 * @brief  Generic library template
 */

#include <cstdint>
#include "version.h"

namespace Lib
{
  void Counter()
  {
    static uint_fast32_t counter = 0;

    counter++;
  }

  int Version()
  {
    return VERSION;
  }
}
