#include "lib.h"
#include "version.h"
#include <stdio.h>

int primes[5] = { 2, 3, 5, 7, 9 };
  
int main()
{
  print(primes, 5);
  
  printf("Library version: %d\n", GetVersion());

  while(1);
}
