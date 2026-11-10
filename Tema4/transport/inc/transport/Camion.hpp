#ifndef TRANSPORT_CAMION_HPP
#define TRANSPORT_CAMION_HPP

#include <transport/IIncarcabil.hpp>
#include <transport/Vehicul.hpp>

#include <memory>
#include <string>

namespace transport::vehicule {

///\brief Subclasa 2: un camion (truck din laborator). E un Vehicul și implementează IIncarcabil (marfă, în kg).
class Camion : public Vehicul, public IIncarcabil
{
public:
    Camion(const std::string& numarInmatriculare, int anFabricatie, int capacitateKg);

    ~Camion() override;

public:
    // Din Vehicul
    std::string tip() const override;

    double costPeKm() const override;                   // crește cu încărcătura

    std::unique_ptr<Vehicul> clone() const override;

    std::string descriere() const override;

    // Din interfața IIncarcabil
    int capacitate() const override;

    int incarcatura() const override;

    std::string unitateDeMasura() const override;

    bool incarca(int kilograme) override;

    void descarca() override;

private:
    int capacitateKg_;
    int incarcaturaKg_;
};

} // namespace transport::vehicule

#endif // TRANSPORT_CAMION_HPP
