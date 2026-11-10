// Partea "csv" a namespace-ului transport::rapoarte (vezi și RaportConsola.cpp).

#include <transport/Rapoarte.hpp>

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

// Același nume ca în RaportConsola.cpp, dar altă funcție: fiecare namespace anonim e propriu fișierului.
std::string separator()
{
    return ",";
}

} // namespace

namespace transport::rapoarte::csv {

void afiseaza(const Flota& flota)
{
    ++rapoarteGenerate;

    std::cout << "    numar" << separator() << "tip" << separator() << "an" << separator() << "lei_pe_km" << std::endl;
    for (std::size_t i = 0; i < flota.marime(); ++i) {
        const vehicule::Vehicul& vehicul = flota[i];
        std::ostringstream cost;
        cost << std::fixed << std::setprecision(2) << vehicul.costPeKm();
        std::cout << "    " << vehicul.numarInmatriculare() << separator() << vehicul.tip() << separator()
                  << vehicul.anFabricatie() << separator() << cost.str() << std::endl;
    }
}

} // namespace transport::rapoarte::csv
