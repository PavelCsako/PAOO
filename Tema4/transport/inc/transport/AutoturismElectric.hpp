#ifndef TRANSPORT_AUTOTURISMELECTRIC_HPP
#define TRANSPORT_AUTOTURISMELECTRIC_HPP

#include <transport/Autoturism.hpp>
#include <transport/IElectric.hpp>

#include <memory>
#include <string>

namespace transport::vehicule {

///\brief Un autoturism electric: moștenire pe două niveluri (Vehicul -> Autoturism -> AutoturismElectric)
/// și, în plus, implementează interfața IElectric (moștenire multiplă de interfețe).
///
/// "final": nicio altă clasă nu mai poate moșteni din ea.
class AutoturismElectric final : public Autoturism, public IElectric
{
public:
    AutoturismElectric(const std::string& numarInmatriculare, int anFabricatie, int locuri, int nivelBaterie);

    ~AutoturismElectric() override;

public:
    // Redefinite din Vehicul / Autoturism
    std::string tip() const override;

    double costPeKm() const override;

    std::unique_ptr<Vehicul> clone() const override;

    std::string descriere() const override;

    // Implementarea interfeței IElectric
    int nivelBaterie() const override;

    void reincarca() override;

    unitati::Distanta autonomie() const override;

private:
    int nivelBaterie_;
};

} // namespace transport::vehicule

#endif // TRANSPORT_AUTOTURISMELECTRIC_HPP
