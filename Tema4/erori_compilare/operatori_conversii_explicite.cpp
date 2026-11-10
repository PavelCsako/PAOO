// 1. Supraîncărcarea operatorilor: constructorul Distanta(double) și operatorul de conversie
// Traseu -> bool sunt "explicit". Așa nu se fac conversii pe care nu le-a cerut nimeni.

#include <transport/Distanta.hpp>
#include <transport/Traseu.hpp>

using transport::unitati::Distanta;
using transport::unitati::Traseu;

int main()
{
    Distanta corect(5.0);           // corect: conversie cerută explicit
    Distanta d = 5.0;               // eroare: 5.0 nu devine automat o Distanta

    Traseu traseu("tur");
    if (traseu) {                   // corect: într-o condiție, explicit operator bool e permis
    }
    bool areOpriri = traseu;        // eroare: conversia implicită la bool nu e permisă
    int numar = traseu + 1;         // eroare: nu există niciun operator+ (Traseu, int)
}
