#ifndef TRANSPORT_AUTOTURISM_HPP
#define TRANSPORT_AUTOTURISM_HPP

#include <transport/Vehicul.hpp>

#include <memory>
#include <string>

namespace transport::vehicule {

///\brief Subclasa 1: un autoturism. Moștenire publică: un autoturism ESTE un vehicul (IS-A).
class Autoturism : public Vehicul
{
public:
    Autoturism(const std::string& numarInmatriculare, int anFabricatie, int locuri);

    ~Autoturism() override;

public:
    // override: compilatorul verifică faptul că funcția chiar redefinește o funcție virtuală din bază
    std::string tip() const override;

    double costPeKm() const override;

    std::unique_ptr<Vehicul> clone() const override;

    std::string descriere() const override;

public:
    // NEVIRTUALĂ: ascunde Vehicul::eticheta(), dar nu o redefinește polimorfic.
    // Prin Vehicul* se va apela tot Vehicul::eticheta() (early binding).
    std::string eticheta() const;

    int locuri() const;

private:
    int locuri_;
};

} // namespace transport::vehicule

#endif // TRANSPORT_AUTOTURISM_HPP
