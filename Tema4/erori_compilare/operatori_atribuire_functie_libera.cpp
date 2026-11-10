// 1. Supraîncărcarea operatorilor: operator= (la fel ca [], () și ->) poate fi DOAR funcție membră.
// Ca funcție liberă, compilatorul îl refuză, chiar dacă semnătura pare corectă.

#include <transport/Traseu.hpp>

using transport::unitati::Traseu;

Traseu& operator=(Traseu& destinatie, const Traseu& sursa)     // eroare: trebuie să fie membru
{
    return destinatie;
}

int main()
{
}
