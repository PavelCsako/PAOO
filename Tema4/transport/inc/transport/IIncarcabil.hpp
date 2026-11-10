#ifndef TRANSPORT_IINCARCABIL_HPP
#define TRANSPORT_IINCARCABIL_HPP

#include <string>

namespace transport::vehicule {

///\brief INTERFAȚĂ: ceva în care se poate încărca o cantitate (marfă, pasageri).
///
/// C++ nu are cuvântul cheie "interface": o interfață este o clasă care are DOAR funcții pur
/// virtuale și un destructor virtual (ca Shape din laborator). Nu are date și nu se pot crea
/// obiecte din ea; spune doar CE trebuie să știe să facă o clasă, nu și CUM.
/// O implementează Camion (kg de marfă) și Autobuz (pasageri).
class IIncarcabil
{
public:
    virtual ~IIncarcabil() = default;           // delete printr-un IIncarcabil* e sigur

    virtual int capacitate() const = 0;

    virtual int incarcatura() const = 0;

    virtual std::string unitateDeMasura() const = 0;

    virtual bool incarca(int cantitate) = 0;    // false dacă s-ar depăși capacitatea

    virtual void descarca() = 0;
};

} // namespace transport::vehicule

#endif // TRANSPORT_IINCARCABIL_HPP
