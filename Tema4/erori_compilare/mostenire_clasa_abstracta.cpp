// 2. Funcții pur virtuale și clase abstracte:
//   - nu se pot crea obiecte dintr-o clasă abstractă (Vehicul are tip(), costPeKm(), clone() = 0);
//   - o clasă derivată care NU definește toate funcțiile pur virtuale rămâne și ea abstractă.

#include <transport/Camion.hpp>
#include <transport/Vehicul.hpp>

#include <memory>
#include <string>

using transport::vehicule::Vehicul;

// Definește doar tip(); costPeKm() și clone() lipsesc => Trotineta e tot abstractă
class Trotineta : public Vehicul
{
public:
    Trotineta()
        : Vehicul("FARA-NUMAR", 2025)
    {
    }

    std::string tip() const override
    {
        return "trotinetă";
    }
};

int main()
{
    transport::vehicule::Camion camion("B-10-TIR", 2019, 12000);
    Vehicul& referinta = camion;    // corect: referință la o clasă abstractă
    Vehicul* pointer = &camion;     // corect: pointer la o clasă abstractă

    Vehicul vehicul("B-00-XXX", 2020);  // eroare: Vehicul e abstractă
    Trotineta trotineta;                // eroare: Trotineta e abstractă (lipsesc costPeKm și clone)
}
