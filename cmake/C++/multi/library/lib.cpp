#include "version.h"

#include <cstdint>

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
