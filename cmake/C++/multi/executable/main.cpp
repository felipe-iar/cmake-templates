/**
  ******************************************************************************
  * @file    main.cpp
  * @brief   Generic application template
  ******************************************************************************
  */

#include <iostream>
#include "lib.h"
  
/**
  * @brief  Function description.
  * @param  Function parameters description.
  * @retval Return value description.
  */
int main(void)
{
  using namespace std;
  
#if !defined(NDEBUG)
  cout << "Welcome!" << endl;
  cout << "You are now using the " << __VERSION__ << endl;
  cout << "Using user library version: " << Lib::Version() << endl;
#endif
  
  while(true)
  {
    Lib::Counter();
  }
}
