#include <transport/AutoturismElectric.hpp>

#include <iostream>

namespace transport::vehicule {

AutoturismElectric::AutoturismElectric(const std::string& numarInmatriculare, int anFabricatie, int locuri,
                                       int nivelBaterie)
    : Autoturism(numarInmatriculare, anFabricatie, locuri)     // baza directă e Autoturism
    , nivelBaterie_(nivelBaterie)
{
    std::cout << "    [AutoturismElectric] constructor: baterie " << nivelBaterie_ << "%" << std::endl;
}

AutoturismElectric::~AutoturismElectric()
{
    std::cout << "    [AutoturismElectric] destructor: " << numarInmatriculare() << std::endl;
}

std::string AutoturismElectric::tip() const
{
    return "autoturism electric";
}

double AutoturismElectric::costPeKm() const
{
    return 0.25 * coeficientUzura();
}

std::unique_ptr<Vehicul> AutoturismElectric::clone() const
{
    return std::make_unique<AutoturismElectric>(*this);
}

std::string AutoturismElectric::descriere() const
{
    // Apelăm explicit versiunea din clasa părinte, apoi adăugăm ce e specific
    return Autoturism::descriere() + ", baterie " + std::to_string(nivelBaterie_) + "%";
}

int AutoturismElectric::nivelBaterie() const
{
    return nivelBaterie_;
}

void AutoturismElectric::reincarca()
{
    nivelBaterie_ = 100;
}

unitati::Distanta AutoturismElectric::autonomie() const
{
    return unitati::Distanta(4.0 * nivelBaterie_);              // 400 km la 100%
}

} // namespace transport::vehicule
