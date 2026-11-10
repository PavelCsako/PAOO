// 3. Spații de nume: două using-directive care aduc același nume în același loc.
// transport::rapoarte::consola::afiseaza și transport::rapoarte::csv::afiseaza au aceeași semnătură,
// deci un apel fără calificare nu mai poate fi rezolvat: e ambiguu. Cu numele complet merge.

#include <transport/Flota.hpp>
#include <transport/Rapoarte.hpp>

using namespace transport::rapoarte::consola;
using namespace transport::rapoarte::csv;

int main()
{
    transport::Flota flota("Transport Rapid");

    transport::rapoarte::csv::afiseaza(flota);  // corect: numele complet spune care funcție
    afiseaza(flota);                            // eroare: consola::afiseaza sau csv::afiseaza?
}
