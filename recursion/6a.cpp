#include <iostream>
#include <cmath> //abs()
#include <iomanip>
using namespace std;

const double PRECISION = 0.001;

double wartoscWielomianu(double x, double*wspolczynniki, int n){
      double wynik = 0.0;
      double potegaX = 1.0;
      for (int i =0; i <=n; i++){
            wynik+= wspolczynniki[i]*potegaX;
            potegaX *= x;
      }
      return wynik;
}

double znajdzMiejsceZerowe(double a, double b, double* wspolczynniki, int n){
      double lewy = a;
      double prawy = b;
      double srodek = (lewy + prawy)/2;
      double val_srodek = wartoscWielomianu(srodek, wspolczynniki, n);
      if ((b-a) < PRECISION || abs(val_srodek)< PRECISION){
            return srodek;
      }
      double val_a = wartoscWielomianu(a,wspolczynniki,n);
      if (val_a*val_srodek <0){
            return znajdzMiejsceZerowe(a,srodek,wspolczynniki,n);
      }
      else{
            return znajdzMiejsceZerowe(srodek,b,wspolczynniki,n);
      }
}

int main(){
    double a, b;
    int n;
    cout << "a: ";
    cin >> a;
    cout << "b: ";
    cin >> b;
    cout << "n: ";
    cin >> n;
    double* wspolczynniki = new double[n+1];
    for (int i =0; i <=n; i++){
      cout << "x" << i << ": ";
      cin >> wspolczynniki[i];
    }
    cout << fixed << setprecision(3);
    //sprawdzenie wartosci na krancach przedzialow
    double val_a = wartoscWielomianu(a, wspolczynniki, n);
    double val_b = wartoscWielomianu(b, wspolczynniki, n);
    if (abs(val_a)<PRECISION){
      cout << "Miejsce zerowe: " << a << endl;
    }
    else if (abs(val_b)<PRECISION){
      cout << "Miejsce zerowe: " << b<< endl;
    }
    //zeby znalesc jedno miejsce zerowe to a i b musza miec rozne znaki bo musza przechodzic przez 0
    else if (val_a*val_b<0){
      double wartosc = znajdzMiejsceZerowe(a,b,wspolczynniki,n);
      cout << "Miejsce zerowe: " << wartosc<< endl;
    }
    else{
      cout << "Brak miejsca zerowego w zadanym przedziale" << endl;
    }
    return 0;
}