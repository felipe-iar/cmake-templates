/**
  ******************************************************************************
  * @file    main.cpp
  * @brief   Generic application template
  ******************************************************************************
  */

#include <cstdint>
#include <iostream>

/**
  * @brief  Function description.
  * @param  Function parameters description.
  * @retval Return value description.
  */
int main(void)
{
  using namespace std;

  static uint_fast32_t counter = 0;

#if !defined(NDEBUG)
  cout << "Welcome!" << endl;
  cout << "You are now using the " << __VERSION__ << endl;
#endif

  while(true)
  {
    ++counter;
  }
}
