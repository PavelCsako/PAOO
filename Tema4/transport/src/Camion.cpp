#include <transport/Camion.hpp>

#include <iostream>

namespace transport::vehicule {

Camion::Camion(const std::string& numarInmatriculare, int anFabricatie, int capacitateKg)
    : Vehicul(numarInmatriculare, anFabricatie)
    , capacitateKg_(capacitateKg)
    , incarcaturaKg_(0)
{
    std::cout << "    [Camion] constructor: capacitate " << capacitateKg_ << " kg" << std::endl;
}

Camion::~Camion()
{
    std::cout << "    [Camion] destructor: " << numarInmatriculare() << std::endl;
}

std::string Camion::tip() const
{
    return "camion";
}

double Camion::costPeKm() const
{
    const double gradDeIncarcare = static_cast<double>(incarcaturaKg_) / capacitateKg_;
    return (2.00 + 1.00 * gradDeIncarcare) * coeficientUzura();
}

std::unique_ptr<Vehicul> Camion::clone() const
{
    return std::make_unique<Camion>(*this);
}

std::string Camion::descriere() const
{
    return Vehicul::descriere() + ", marfă " + std::to_string(incarcaturaKg_) + "/" + std::to_string(capacitateKg_)
           + " kg";
}

int Camion::capacitate() const
{
    return capacitateKg_;
}

int Camion::incarcatura() const
{
    return incarcaturaKg_;
}

std::string Camion::unitateDeMasura() const
{
    return "kg";
}

bool Camion::incarca(int kilograme)
{
    if (incarcaturaKg_ + kilograme > capacitateKg_) {
        return false;
    }
    incarcaturaKg_ += kilograme;
    return true;
}

void Camion::descarca()
{
    incarcaturaKg_ = 0;
}

} // namespace transport::vehicule
