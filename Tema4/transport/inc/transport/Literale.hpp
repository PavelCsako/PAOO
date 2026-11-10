#ifndef TRANSPORT_LITERALE_HPP
#define TRANSPORT_LITERALE_HPP

#include <transport/Distanta.hpp>

namespace transport::unitati::literale {

// Literale definite de utilizator (tot supraîncărcări de operatori: operator"").
// Sunt într-un namespace separat, ca std::literals din biblioteca standard: le folosește doar cine
// scrie explicit  using namespace transport::unitati::literale;  și apoi  170_km, 2.5_km, 800_m.
Distanta operator""_km(long double kilometri);

Distanta operator""_km(unsigned long long kilometri);

Distanta operator""_m(unsigned long long metri);

} // namespace transport::unitati::literale

#endif // TRANSPORT_LITERALE_HPP
