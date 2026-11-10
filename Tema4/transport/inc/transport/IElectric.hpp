#ifndef TRANSPORT_IELECTRIC_HPP
#define TRANSPORT_IELECTRIC_HPP

#include <transport/Distanta.hpp>

namespace transport::vehicule {

///\brief INTERFAȚĂ: un vehicul cu baterie. O implementează AutoturismElectric.
///
/// O clasă poate implementa mai multe interfețe (moștenire multiplă), dar poate avea o singură
/// clasă de bază "cu date": AutoturismElectric moștenește din Autoturism și din IElectric.
class IElectric
{
public:
    virtual ~IElectric() = default;

    virtual int nivelBaterie() const = 0;       // procente, 0-100

    virtual void reincarca() = 0;               // bateria ajunge la 100%

    virtual unitati::Distanta autonomie() const = 0;
};

} // namespace transport::vehicule

#endif // TRANSPORT_IELECTRIC_HPP
