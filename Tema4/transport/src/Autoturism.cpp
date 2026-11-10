#include <transport/Autoturism.hpp>

#include <iostream>

namespace transport::vehicule {

Autoturism::Autoturism(const std::string& numarInmatriculare, int anFabricatie, int locuri)
    : Vehicul(numarInmatriculare, anFabricatie)     // întâi partea de bază, cu argumentele ei
    , locuri_(locuri)
{
    std::cout << "    [Autoturism] constructor: " << locuri_ << " locuri" << std::endl;
}

Autoturism::~Autoturism()
{
    std::cout << "    [Autoturism] destructor: " << numarInmatriculare() << std::endl;
}

std::string Autoturism::tip() const
{
    return "autoturism";
}

double Autoturism::costPeKm() const
{
    return 0.70 * coeficientUzura();                // coeficientUzura() e protected în Vehicul
}

std::unique_ptr<Vehicul> Autoturism::clone() const
{
    return std::make_unique<Autoturism>(*this);
}

std::string Autoturism::descriere() const
{
    return Vehicul::descriere() + ", " + std::to_string(locuri_) + " locuri";   // completează versiunea din bază
}

std::string Autoturism::eticheta() const
{
    return "autoturism " + numarInmatriculare();
}

int Autoturism::locuri() const
{
    return locuri_;
}

} // namespace transport::vehicule
