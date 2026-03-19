#include <iostream>
#include <cstdint> //int32_t
#include <cmath>
using namespace std;

void u1(int32_t n, int position){
      if (position <0) return; //wszystkie bity przetworzone
      int32_t m = abs(n);
      int bit = (m >> position) & 1;
      if (n >= 0){
            cout << bit;
      }else{
            cout << (1-bit);//jesli ujemna lizba to zamiana
      }
      u1(n, position -1);
}

int main(){
      int32_t n;
      cout << "N: ";
      cin >> n;
      cout << "Bity: ";
      u1(n,31);//ostatnia pozycja bitu
      return 0;
}