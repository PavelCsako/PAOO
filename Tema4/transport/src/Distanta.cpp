#include <transport/Distanta.hpp>

#include <cmath>
#include <ostream>
#include <string>

namespace transport::unitati {

Distanta::Distanta()
    : metri_(0)
{
}

Distanta::Distanta(double kilometri)
    : metri_(std::llround(kilometri * 1000.0))
{
}

Distanta Distanta::dinMetri(long long metri)
{
    Distanta rezultat;
    rezultat.metri_ = metri;
    return rezultat;
}

double Distanta::kilometri() const
{
    return static_cast<double>(metri_) / 1000.0;
}

long long Distanta::metri() const
{
    return metri_;
}

// ---------------------------------------------------------------------------
// Atribuiri compuse: modifică *this și îl întorc prin referință
// ---------------------------------------------------------------------------

Distanta& Distanta::operator+=(const Distanta& alta)
{
    metri_ += alta.metri_;
    return *this;
}

Distanta& Distanta::operator-=(const Distanta& alta)
{
    metri_ -= alta.metri_;
    return *this;
}

Distanta& Distanta::operator*=(double factor)
{
    metri_ = std::llround(static_cast<double>(metri_) * factor);
    return *this;
}

// ---------------------------------------------------------------------------
// Operatori aritmetici: scriși cu ajutorul celor compuși (o copie, apoi +=)
// ---------------------------------------------------------------------------

Distanta Distanta::operator+(const Distanta& alta) const
{
    Distanta rezultat(*this);
    rezultat += alta;
    return rezultat;
}

Distanta Distanta::operator-(const Distanta& alta) const
{
    Distanta rezultat(*this);
    rezultat -= alta;
    return rezultat;
}

Distanta Distanta::operator*(double factor) const
{
    Distanta rezultat(*this);
    rezultat *= factor;
    return rezultat;
}

// ---------------------------------------------------------------------------
// Comparații: toate se reduc la == și <
// ---------------------------------------------------------------------------

bool Distanta::operator==(const Distanta& alta) const
{
    return metri_ == alta.metri_;
}

bool Distanta::operator!=(const Distanta& alta) const
{
    return !(*this == alta);
}

bool Distanta::operator<(const Distanta& alta) const
{
    return metri_ < alta.metri_;
}

bool Distanta::operator>(const Distanta& alta) const
{
    return alta < *this;
}

bool Distanta::operator<=(const Distanta& alta) const
{
    return !(alta < *this);
}

bool Distanta::operator>=(const Distanta& alta) const
{
    return !(*this < alta);
}

// ---------------------------------------------------------------------------
// Prieteni (friend): funcții libere care au acces la membrul privat metri_
// ---------------------------------------------------------------------------

Distanta operator*(double factor, const Distanta& distanta)
{
    return distanta * factor;           // refolosim operatorul membru
}

std::ostream& operator<<(std::ostream& iesire, const Distanta& distanta)
{
    // "170 km", "12.5 km", "0.75 km": fără zerouri inutile, fără să schimbăm formatul lui iesire
    const long long metri = distanta.metri_ < 0 ? -distanta.metri_ : distanta.metri_;
    std::string text = std::to_string(metri / 1000);
    long long rest = metri % 1000;
    if (rest != 0) {
        std::string zecimale = std::to_string(rest + 1000).substr(1);   // 3 cifre, cu zerouri în față
        while (zecimale.back() == '0') {
            zecimale.pop_back();
        }
        text += "." + zecimale;
    }
    return iesire << (distanta.metri_ < 0 ? "-" : "") << text << " km";
}

} // namespace transport::unitati
