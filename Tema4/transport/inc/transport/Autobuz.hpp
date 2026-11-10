#ifndef TRANSPORT_AUTOBUZ_HPP
#define TRANSPORT_AUTOBUZ_HPP

#include <transport/IIncarcabil.hpp>
#include <transport/Vehicul.hpp>

#include <memory>
#include <string>

namespace transport::vehicule {

///\brief Subclasa 3: un autobuz. E un Vehicul și implementează IIncarcabil (pasageri).
class Autobuz : public Vehicul, public IIncarcabil
{
public:
    Autobuz(const std::string& numarInmatriculare, int anFabricatie, int locuri);

    ~Autobuz() override;

public:
    // Din Vehicul
    std::string tip() const override;

    double costPeKm() const override;

    std::unique_ptr<Vehicul> clone() const override;

    std::string descriere() const override;

    // Din interfața IIncarcabil
    int capacitate() const override;

    int incarcatura() const override;

    std::string unitateDeMasura() const override;

    bool incarca(int pasageri) override;

    void descarca() override;

private:
    int locuri_;
    int pasageri_;
};

} // namespace transport::vehicule

#endif // TRANSPORT_AUTOBUZ_HPP
