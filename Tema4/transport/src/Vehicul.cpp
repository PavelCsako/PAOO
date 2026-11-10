#include <transport/Vehicul.hpp>

#include <iostream>
#include <sstream>

namespace transport::vehicule {

namespace {

constexpr int anulCurent = 2026;

} // namespace

Vehicul::Vehicul(const std::string& numarInmatriculare, int anFabricatie)
    : numarInmatriculare_(numarInmatriculare)
    , anFabricatie_(anFabricatie)
    , kilometraj_()
{
    std::cout << "    [Vehicul] constructor: " << numarInmatriculare_ << std::endl;
}

Vehicul::Vehicul(const Vehicul& altul)
    : numarInmatriculare_(altul.numarInmatriculare_)
    , anFabricatie_(altul.anFabricatie_)
    , kilometraj_(altul.kilometraj_)
{
    std::cout << "    [Vehicul] copy constructor: " << numarInmatriculare_ << std::endl;
}

Vehicul::~Vehicul()
{
    std::cout << "    [Vehicul] destructor: " << numarInmatriculare_ << std::endl;
}

std::string Vehicul::descriere() const
{
    std::ostringstream text;
    // tip() e virtuală: chiar și apelată de aici, din clasa de bază, dă tipul real al obiectului
    text << tip() << " " << numarInmatriculare_ << " (" << anFabricatie_ << ", " << kilometraj_ << " parcurși)";
    return text.str();
}

const std::string& Vehicul::numarInmatriculare() const
{
    return numarInmatriculare_;
}

int Vehicul::anFabricatie() const
{
    return anFabricatie_;
}

unitati::Distanta Vehicul::kilometraj() const
{
    return kilometraj_;
}

void Vehicul::parcurge(const unitati::Traseu& traseu)
{
    kilometraj_ += traseu.lungime();
}

double Vehicul::costDrum(const unitati::Traseu& traseu) const
{
    return traseu.lungime().kilometri() * costPeKm();      // costPeKm() se alege după tipul real
}

std::string Vehicul::eticheta() const
{
    return "vehicul " + numarInmatriculare_;
}

double Vehicul::coeficientUzura() const
{
    return 1.0 + 0.02 * (anulCurent - anFabricatie_);
}

} // namespace transport::vehicule
