#ifndef TRANSPORT_VEHICUL_HPP
#define TRANSPORT_VEHICUL_HPP

#include <transport/Distanta.hpp>
#include <transport/Traseu.hpp>

#include <memory>
#include <string>

namespace transport::vehicule {

///\brief Clasa de bază ABSTRACTĂ a tuturor vehiculelor (road_vehicle / figure din laborator).
///
/// Are trei feluri de funcții:
///   - PUR VIRTUALE (= 0): fiecare tip concret de vehicul trebuie să le definească; din cauza lor
///     clasa e abstractă și nu se pot crea obiecte Vehicul;
///   - VIRTUALE cu implementare: clasele derivate le pot redefini (override); prin Vehicul* sau
///     Vehicul& se apelează versiunea tipului real al obiectului (late binding);
///   - NEVIRTUALE: același comportament pentru toate vehiculele; prin Vehicul* se apelează mereu
///     versiunea din Vehicul (early binding).
/// Datele sunt private; clasele derivate primesc acces controlat prin funcții protected.
class Vehicul
{
public:
    Vehicul(const std::string& numarInmatriculare, int anFabricatie);

    virtual ~Vehicul();                                     // virtual: delete prin Vehicul* e sigur

public:
    // Pur virtuale: CE trebuie să știe orice vehicul, fără să spună CUM
    virtual std::string tip() const = 0;

    virtual double costPeKm() const = 0;                    // lei pe kilometru

    virtual std::unique_ptr<Vehicul> clone() const = 0;     // copie cu tipul real (folosită de Flota)

    // Virtuală cu implementare implicită: clasele derivate o pot completa
    virtual std::string descriere() const;

public:
    // Nevirtuale
    const std::string& numarInmatriculare() const;

    int anFabricatie() const;

    unitati::Distanta kilometraj() const;

    void parcurge(const unitati::Traseu& traseu);           // adaugă lungimea traseului la kilometraj

    double costDrum(const unitati::Traseu& traseu) const;   // nevirtuală, dar apelează costPeKm(), virtuală

    std::string eticheta() const;                           // nevirtuală (pentru demonstrația early binding)

protected:
    // Accesibile din clasele derivate, dar nu și din exterior
    Vehicul(const Vehicul& altul);                          // folosit de clone() în clasele derivate

    Vehicul& operator=(const Vehicul&) = delete;            // a = b prin Vehicul& ar copia doar partea de bază

    double coeficientUzura() const;                         // 1.00 pentru un vehicul nou, +2% pe an

private:
    std::string numarInmatriculare_;
    int anFabricatie_;
    unitati::Distanta kilometraj_;
};

} // namespace transport::vehicule

#endif // TRANSPORT_VEHICUL_HPP
