#include <transport/Autobuz.hpp>

#include <iostream>

namespace transport::vehicule {

Autobuz::Autobuz(const std::string& numarInmatriculare, int anFabricatie, int locuri)
    : Vehicul(numarInmatriculare, anFabricatie)
    , locuri_(locuri)
    , pasageri_(0)
{
    std::cout << "    [Autobuz] constructor: " << locuri_ << " locuri" << std::endl;
}

Autobuz::~Autobuz()
{
    std::cout << "    [Autobuz] destructor: " << numarInmatriculare() << std::endl;
}

std::string Autobuz::tip() const
{
    return "autobuz";
}

double Autobuz::costPeKm() const
{
    return 1.50 * coeficientUzura();
}

std::unique_ptr<Vehicul> Autobuz::clone() const
{
    return std::make_unique<Autobuz>(*this);
}

std::string Autobuz::descriere() const
{
    return Vehicul::descriere() + ", pasageri " + std::to_string(pasageri_) + "/" + std::to_string(locuri_);
}

int Autobuz::capacitate() const
{
    return locuri_;
}

int Autobuz::incarcatura() const
{
    return pasageri_;
}

std::string Autobuz::unitateDeMasura() const
{
    return "pasageri";
}

bool Autobuz::incarca(int pasageri)
{
    if (pasageri_ + pasageri > locuri_) {
        return false;
    }
    pasageri_ += pasageri;
    return true;
}

void Autobuz::descarca()
{
    pasageri_ = 0;
}

} // namespace transport::vehicule
