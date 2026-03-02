
#include "lib.h"
#include "version.h"

std::vector<int> primes{ 2, 3, 5, 7 };
std::vector<char> hello{ 'h', 'e', 'l', 'l', 'o' };
  
int main()
{
  using namespace std;

  Lib::BitString<int> MyPrimes(primes);
  MyPrimes.print();
  Lib::BitString<char> MyHello(hello);
  MyHello.print();
  
  cout << "Build type: " << Lib::GetBuildType() << endl;
  cout << "Library version: " << Lib::GetVersion() << endl;
  
  while(1);
}
