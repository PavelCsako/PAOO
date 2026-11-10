#ifndef TRANSPORT_RAPOARTE_HPP
#define TRANSPORT_RAPOARTE_HPP

#include <transport/Flota.hpp>

namespace transport::rapoarte {

// Variabilă la nivel de namespace (ca upperbound / lowerbound din CounterNameSpace, în laborator).
// "inline" (C++17): o singură variabilă în tot programul, deși header-ul e inclus în mai multe fișiere.
inline int rapoarteGenerate = 0;

// Două namespace-uri imbricate cu funcții care au ACELAȘI nume. Nu e niciun conflict, pentru că
// numele lor complete sunt diferite: transport::rapoarte::consola::afiseaza și ...::csv::afiseaza.
namespace consola {

void afiseaza(const Flota& flota);      // tabel pentru terminal (implementat în RaportConsola.cpp)

} // namespace consola

namespace csv {

void afiseaza(const Flota& flota);      // valori separate prin virgulă (implementat în RaportCsv.cpp)

} // namespace csv

} // namespace transport::rapoarte

#endif // TRANSPORT_RAPOARTE_HPP
