// 2. Funcții virtuale: cuvintele cheie "override" și "final" (C++11).
//   - override: compilatorul verifică faptul că funcția chiar redefinește o funcție virtuală din bază.
//     Fără override, o greșeală de semnătură ar crea, în tăcere, o funcție NOUĂ, nevirtuală.
//   - final: din AutoturismElectric nu se mai poate moșteni.

#include <transport/Autoturism.hpp>
#include <transport/AutoturismElectric.hpp>

#include <string>

class AutoturismDeLux : public transport::vehicule::Autoturism
{
public:
    using Autoturism::Autoturism;

    std::string descriere() override        // eroare: lipsește const, deci nu redefinește nimic
    {
        return "de lux";
    }
};

class AutoturismElectricSport : public transport::vehicule::AutoturismElectric     // eroare: clasa de bază e final
{
};

int main()
{
}
