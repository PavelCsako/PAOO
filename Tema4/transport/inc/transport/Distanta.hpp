#ifndef TRANSPORT_DISTANTA_HPP
#define TRANSPORT_DISTANTA_HPP

#include <iosfwd>

namespace transport::unitati {

///\brief O distanță, păstrată intern în metri întregi (fără erori de rotunjire la adunări).
///
/// Clasa arată cele două feluri de a supraîncărca un operator (ca Point din laborator):
///   - ca funcție MEMBRĂ, când operandul din stânga este o Distanta:   a + b, a * 2, a += b, a < b
///   - ca funcție PRIETENĂ (friend), când operandul din stânga NU e o Distanta:   2 * a, std::cout << a
///
/// Copy/move assignment: cele generate de compilator sunt corecte, pentru că singurul membru e un
/// număr. Operatorii de atribuire scriși de mână sunt în clasa Traseu, care deține memorie pe heap.
class Distanta
{
public:
    Distanta();                                         // 0 km

    explicit Distanta(double kilometri);                // explicit: un simplu 5.0 nu devine distanță

    static Distanta dinMetri(long long metri);

public:
    double kilometri() const;

    long long metri() const;

public:
    // Operatori de atribuire compuși: modifică obiectul și întorc *this (ca la int)
    Distanta& operator+=(const Distanta& alta);
    Distanta& operator-=(const Distanta& alta);
    Distanta& operator*=(double factor);

    // Operatori aritmetici: întorc o distanță NOUĂ, obiectul rămâne neschimbat (const)
    Distanta operator+(const Distanta& alta) const;
    Distanta operator-(const Distanta& alta) const;
    Distanta operator*(double factor) const;           // a * 2

    // Operatori de comparație
    bool operator==(const Distanta& alta) const;
    bool operator!=(const Distanta& alta) const;
    bool operator<(const Distanta& alta) const;
    bool operator>(const Distanta& alta) const;
    bool operator<=(const Distanta& alta) const;
    bool operator>=(const Distanta& alta) const;

    // Prieteni: operandul din stânga nu este o Distanta, deci nu pot fi funcții membre
    friend Distanta operator*(double factor, const Distanta& distanta);         // 2 * a
    friend std::ostream& operator<<(std::ostream& iesire, const Distanta& distanta);

private:
    long long metri_;
};

} // namespace transport::unitati

#endif // TRANSPORT_DISTANTA_HPP
