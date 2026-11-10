// Partea "consola" a namespace-ului transport::rapoarte. Namespace-ul e împărțit în mai multe
// fișiere (Rapoarte.hpp, RaportConsola.cpp, RaportCsv.cpp): toate blocurile formează ACELAȘI namespace.

#include <transport/Rapoarte.hpp>

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

// Namespace ANONIM: numele de aici sunt vizibile doar în acest fișier (legătură internă).
// RaportCsv.cpp are și el o funcție separator(), în namespace-ul lui anonim: nu e niciun conflict
// la link-editare, pentru că fiecare e "privată" fișierului ei.
std::string separator()
{
    return " | ";
}

std::string coloana(const std::string& text, std::size_t latime)
{
    std::size_t caractere = 0;
    for (unsigned char octet : text) {
        if ((octet & 0xC0) != 0x80) {
            ++caractere;
        }
    }
    return caractere >= latime ? text : text + std::string(latime - caractere, ' ');
}

} // namespace

namespace transport::rapoarte::consola {

void afiseaza(const Flota& flota)
{
    ++rapoarteGenerate;                 // variabila comună a namespace-ului transport::rapoarte

    std::cout << "    Raport (consolă) pentru flota " << flota.nume() << std::endl
              << "    " << coloana("număr", 10) << separator() << coloana("tip", 20) << separator() << coloana("an", 4)
              << separator() << "cost/km" << std::endl;
    for (std::size_t i = 0; i < flota.marime(); ++i) {
        const vehicule::Vehicul& vehicul = flota[i];
        std::ostringstream cost;
        cost << std::fixed << std::setprecision(2) << vehicul.costPeKm() << " lei";
        std::cout << "    " << coloana(vehicul.numarInmatriculare(), 10) << separator() << coloana(vehicul.tip(), 20)
                  << separator() << vehicul.anFabricatie() << separator() << cost.str() << std::endl;
    }
}

} // namespace transport::rapoarte::consola
