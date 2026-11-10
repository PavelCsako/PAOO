#ifndef TRANSPORT_FLOTA_HPP
#define TRANSPORT_FLOTA_HPP

#include <transport/Vehicul.hpp>

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

namespace transport {

///\brief Flota firmei: vehicule de tipuri diferite, ținute prin pointeri la clasa de bază.
///
/// Leagă cele două cerințe:
///   - moștenire: containerul ține std::unique_ptr<Vehicul>, iar fiecare element poate fi Camion,
///     Autobuz etc. Funcțiile virtuale se apelează după tipul real al fiecăruia;
///   - operatori: copy assignment trebuie să copieze fiecare vehicul CU TIPUL LUI REAL. Nu se poate
///     scrie "new Vehicul(*v)" (Vehicul e abstract, iar copia ar pierde partea derivată), așa că
///     fiecare vehicul se copiază singur prin funcția virtuală clone().
class Flota
{
public:
    explicit Flota(const std::string& nume);

    Flota(const Flota& alta);                                   // copie în adâncime, cu clone()

    Flota(Flota&& alta) noexcept;

    ~Flota();

public:
    Flota& operator=(const Flota& alta);                        // copy assignment (copy and swap)
    Flota& operator=(Flota&& alta) noexcept;                    // move assignment

    Flota& operator+=(std::unique_ptr<vehicule::Vehicul> vehicul);   // flota preia vehiculul

    vehicule::Vehicul& operator[](std::size_t index);
    const vehicule::Vehicul& operator[](std::size_t index) const;

    friend std::ostream& operator<<(std::ostream& iesire, const Flota& flota);

public:
    const std::string& nume() const;

    std::size_t marime() const;

    void swap(Flota& alta) noexcept;

private:
    std::string nume_;
    std::vector<std::unique_ptr<vehicule::Vehicul>> vehicule_;
};

} // namespace transport

#endif // TRANSPORT_FLOTA_HPP
