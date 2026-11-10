// 2. Moștenire și încapsulare:
//   - membrii PRIVATE ai bazei nu sunt accesibili nici din clasa derivată (o derivată îi conține, dar
//     nu îi poate folosi direct, ca wheels din road_vehicle);
//   - membrii PROTECTED sunt accesibili din clasa derivată, dar nu și din exterior.

#include <transport/Vehicul.hpp>

#include <memory>
#include <string>

using transport::vehicule::Vehicul;

class Microbuz : public Vehicul
{
public:
    Microbuz()
        : Vehicul("B-77-MIC", 2022)
    {
    }

    std::string tip() const override
    {
        return "microbuz";
    }

    double costPeKm() const override
    {
        return 1.10 * coeficientUzura();            // corect: coeficientUzura() e protected
    }

    std::unique_ptr<Vehicul> clone() const override
    {
        return std::make_unique<Microbuz>(*this);
    }

    int vechime() const
    {
        return 2026 - anFabricatie_;                // eroare: anFabricatie_ e private în Vehicul
    }
};

int main()
{
    Microbuz microbuz;
    double coeficient = microbuz.coeficientUzura(); // eroare: protected, inaccesibil din exterior
}
