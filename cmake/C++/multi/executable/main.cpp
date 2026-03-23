/**
 * @file   main.cpp
 * @brief  Generic application template
 */

#include <iostream>
#include "lib.h"
  
/**
 * @brief  The main function.
 * @param  None.
 * @retval None.
 */
int main(void)
{
  using namespace std;
  
#if !defined(NDEBUG)
  cout << "Welcome!" << endl;
  cout << "You are now using the " << __VERSION__ << endl;
  cout << "Application library version: " << Lib::Version() << endl;
#endif
  
  while(true)
  {
    Lib::Counter();
  }
}
