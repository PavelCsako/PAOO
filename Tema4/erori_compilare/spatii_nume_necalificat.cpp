// 3. Spații de nume: un nume dintr-un namespace nu e vizibil în afara lui fără ::, fără using
// sau fără alias. Includerea header-ului nu e suficientă.

#include <transport/Camion.hpp>
#include <transport/Distanta.hpp>

int main()
{
    transport::unitati::Distanta corect(5.0);   // corect: nume complet

    Distanta distanta(5.0);                     // eroare: Distanta nu e în namespace-ul global
    Camion camion("B-10-TIR", 2019, 12000);     // eroare: la fel, e în transport::vehicule
}
