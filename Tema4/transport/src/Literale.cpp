#include <transport/Literale.hpp>

namespace transport::unitati::literale {

Distanta operator""_km(long double kilometri)
{
    return Distanta(static_cast<double>(kilometri));
}

Distanta operator""_km(unsigned long long kilometri)
{
    return Distanta(static_cast<double>(kilometri));
}

Distanta operator""_m(unsigned long long metri)
{
    return Distanta::dinMetri(static_cast<long long>(metri));
}

} // namespace transport::unitati::literale
