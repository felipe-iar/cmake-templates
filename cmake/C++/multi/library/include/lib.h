#pragma once
#include <bitset>
#include <iostream>
#include <string>
#include <vector>

namespace Lib
{
  template <typename T> class BitString
  {
  public:
    BitString(std::vector<T> const &vec);
    ~BitString();
    void print();  

  private:
    std::vector<T> v_;
  };

  template <typename T>
  BitString<T>::BitString(std::vector<T> const &vec) : v_(vec) { }

  template <typename T>
  BitString<T>::~BitString() { v_.clear(); }

  template <typename T>
  void BitString<T>::print()
  {
    using namespace std;
    for (auto const &i : v_)
      cout << dec << i << "=="
           << hex << "0x" << (int)i << "=="
           << bitset<8*sizeof(T)>(i)
           << endl;
  }
}
