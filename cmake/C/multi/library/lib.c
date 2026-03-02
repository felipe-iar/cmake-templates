#include "lib.h"
#include <stdio.h>
#include <limits.h>

#define BITS_PER_INT (sizeof(int) * CHAR_BIT)

void print(const int *vec, int size)
{
  int buffer[BITS_PER_INT] = { 0 };
  for (size_t i = 0; i < size; i++)
  {
    printf("%d==0x%x==", vec[i], vec[i]);
    for (size_t bit = 0; bit < BITS_PER_INT; ++bit)
    {
      buffer[BITS_PER_INT - 1 - bit] = (vec[i] >> bit) & 0x01;
      printf("%d", buffer[bit]);
    }
    printf("\n");
  }
}
