// Cerința 2: moștenire, funcții virtuale, funcții pur virtuale, interfețe.

#include "demonstratii.hpp"
#include "exemple_mostenire.hpp"

#include <transport/Autobuz.hpp>
#include <transport/Autoturism.hpp>
#include <transport/AutoturismElectric.hpp>
#include <transport/Camion.hpp>
#include <transport/Flota.hpp>
#include <transport/IElectric.hpp>
#include <transport/IIncarcabil.hpp>
#include <transport/Traseu.hpp>
#include <transport/Vehicul.hpp>

#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>

using transport::Flota;
using transport::unitati::Distanta;
using transport::unitati::Oprire;
using transport::unitati::Traseu;
using transport::vehicule::Autobuz;
using transport::vehicule::Autoturism;
using transport::vehicule::AutoturismElectric;
using transport::vehicule::Camion;
using transport::vehicule::IElectric;
using transport::vehicule::IIncarcabil;
using transport::vehicule::Vehicul;

// Verificări la compilare despre ierarhie
static_assert(std::is_abstract_v<Vehicul> && std::is_abstract_v<IIncarcabil> && std::is_abstract_v<IElectric>,
              "clasele cu funcții pur virtuale sunt abstracte");
static_assert(!std::is_abstract_v<Autoturism> && !std::is_abstract_v<AutoturismElectric>
                  && !std::is_abstract_v<Camion> && !std::is_abstract_v<Autobuz>,
              "clasele derivate definesc toate funcțiile pur virtuale, deci nu mai sunt abstracte");
static_assert(std::has_virtual_destructor_v<Vehicul> && std::has_virtual_destructor_v<IIncarcabil>
                  && std::has_virtual_destructor_v<IElectric>,
              "destructor virtual în fiecare clasă de bază polimorfică");
static_assert(std::is_base_of_v<Vehicul, AutoturismElectric> && std::is_base_of_v<Autoturism, AutoturismElectric>
                  && std::is_base_of_v<IElectric, AutoturismElectric> && std::is_base_of_v<IIncarcabil, Camion>,
              "relațiile de moștenire");
static_assert(std::is_final_v<AutoturismElectric>, "AutoturismElectric e final");
static_assert(!std::is_copy_assignable_v<Vehicul>, "fără atribuire prin Vehicul&: ar copia doar partea de bază");
static_assert(!std::has_virtual_destructor_v<exemple::JurnalFaraDestructorVirtual>, "exemplul greșit");

namespace demo {

namespace {

std::string lei(double valoare)
{
    std::ostringstream text;
    text << std::fixed << std::setprecision(2) << valoare << " lei";
    return text.str();
}

void ierarhia()
{
    subtitlu("2.a) Ierarhia de clase din biblioteca transport (namespace transport::vehicule)");
    std::cout << "  Vehicul               clasă ABSTRACTĂ: tip(), costPeKm(), clone() pur virtuale; destructor virtual"
              << std::endl
              << "   ├── Autoturism                     subclasa 1" << std::endl
              << "   │    └── AutoturismElectric        final; implementează și interfața IElectric" << std::endl
              << "   ├── Camion                         subclasa 2; implementează și interfața IIncarcabil"
              << std::endl
              << "   └── Autobuz                        subclasa 3; implementează și interfața IIncarcabil"
              << std::endl
              << "  IIncarcabil, IElectric  INTERFEȚE: doar funcții pur virtuale + destructor virtual" << std::endl;
}

void ordineaConstructorilor()
{
    subtitlu("2.b) Construcția: întâi clasa de bază, apoi cea derivată. Distrugerea: invers");

    std::cout << "  { Camion camion(\"B-10-TIR\", 2019, 12000); }" << std::endl;
    {
        Camion camion("B-10-TIR", 2019, 12000);
    }
    std::cout << "  { AutoturismElectric electric(\"CJ-01-EVE\", 2024, 5, 80); }   // trei niveluri" << std::endl;
    {
        AutoturismElectric electric("CJ-01-EVE", 2024, 5, 80);
    }
    std::cout << "=> Constructorul derivatei transmite argumentele bazei în lista de inițializare:" << std::endl
              << "   Camion(...) : Vehicul(numarInmatriculare, anFabricatie), capacitateKg_(...)" << std::endl;
}

void functiiVirtuale(Vehicul* const (&vehicule)[4], Camion& camion)
{
    subtitlu("2.c) Funcții virtuale: prin Vehicul* se apelează versiunea tipului REAL (late binding)");

    std::cout << "  Vehicul* vehicule[] = { &dacia, &tesla, &camion, &autobuz };" << std::endl;
    for (Vehicul* vehicul : vehicule) {
        std::cout << "  " << aliniaza("p->tip() = " + vehicul->tip(), 34)
                  << "p->costPeKm() = " << lei(vehicul->costPeKm()) << "/km" << std::endl
                  << "      p->descriere() = " << vehicul->descriere() << std::endl;
    }

    Vehicul& referinta = camion;
    std::cout << "  Vehicul& referinta = camion;  referinta.tip() = " << referinta.tip()
              << "   // merge și prin referință" << std::endl
              << "=> Același apel, p->costPeKm(), dă rezultate diferite: \"o interfață, mai multe metode\"." << std::endl
              << "   Descrierea folosește Vehicul::descriere(), completată de fiecare clasă derivată." << std::endl;
}

void legareTimpurieSiTarzie(Autoturism& dacia)
{
    subtitlu("2.d) Funcție virtuală vs. funcție nevirtuală redefinită (late vs. early binding)");

    Vehicul* pointer = &dacia;
    std::cout << "  Vehicul* pointer = &dacia;   (dacia este un Autoturism)" << std::endl
              << "  " << aliniaza("pointer->tip()", 22) << aliniaza("= " + pointer->tip(), 26)
              << "virtuală: decide tipul REAL, la rulare" << std::endl
              << "  " << aliniaza("pointer->eticheta()", 22) << aliniaza("= " + pointer->eticheta(), 26)
              << "nevirtuală: decide tipul POINTERULUI, la compilare" << std::endl
              << "  " << aliniaza("dacia.eticheta()", 22) << aliniaza("= " + dacia.eticheta(), 26)
              << "apelată direct pe Autoturism" << std::endl
              << "=> Autoturism::eticheta() doar ascunde Vehicul::eticheta(). Fără \"virtual\" în bază, un pointer"
              << std::endl
              << "   la bază nu ajunge la ea. De aceea funcțiile pe care derivatele le redefinesc sunt virtuale."
              << std::endl;
}

void nevirtualaApeleazaVirtuala(Vehicul* const (&vehicule)[4], Camion& camion)
{
    subtitlu("2.e) O funcție nevirtuală din bază care apelează una virtuală");

    Traseu traseu("București - Cluj");
    traseu += Oprire{"București", Distanta()};
    traseu += Oprire{"Pitești", Distanta(125)};
    traseu += Oprire{"Sibiu", Distanta(155)};
    traseu += Oprire{"Cluj", Distanta(175)};
    std::cout << "  " << traseu << std::endl
              << "  Vehicul::costDrum(traseu) e NEVIRTUALĂ: lungime * costPeKm(), iar costPeKm() e virtuală:" << std::endl;
    for (Vehicul* vehicul : vehicule) {
        vehicul->parcurge(traseu);
        std::cout << "    " << aliniaza(vehicul->tip(), 22) << lei(vehicul->costDrum(traseu)) << std::endl;
    }
    camion.incarca(9000);
    std::cout << "  camion.incarca(9000);   // costul camionului depinde și de încărcătură" << std::endl
              << "    " << aliniaza(camion.tip(), 22) << lei(camion.costDrum(traseu)) << std::endl;
    camion.descarca();
    std::cout << "  După drum, fiecare vehicul are kilometrajul actualizat (parcurge(), tot nevirtuală): "
              << vehicule[0]->kilometraj() << std::endl;
}

void claseAbstracte()
{
    subtitlu("2.f) Funcții pur virtuale și clase abstracte");
    std::cout << "  virtual std::string tip() const = 0;    // în Vehicul: \"= 0\" o face pur virtuală" << std::endl
              << "  Vehicul v(\"B-00-XXX\", 2020);           -> NU compilează: Vehicul e abstractă (make erori)" << std::endl
              << "  Vehicul* p;  Vehicul& r = camion;      -> corect: pointerii și referințele sunt permise" << std::endl
              << "  O derivată care nu definește toate funcțiile pur virtuale rămâne și ea abstractă (make erori)."
              << std::endl;
}

// Funcția știe doar de interfață: nu știe dacă primește un Camion, un Autobuz sau altceva
void imbarca(IIncarcabil& incarcabil, int cantitate)
{
    const bool reusit = incarcabil.incarca(cantitate);
    std::cout << "    incarca(" << cantitate << " " << incarcabil.unitateDeMasura() << ") -> "
              << (reusit ? "reușit" : "REFUZAT, depășește capacitatea") << ", acum " << incarcabil.incarcatura() << "/"
              << incarcabil.capacitate() << " " << incarcabil.unitateDeMasura() << std::endl;
}

void interfete(Vehicul* const (&vehicule)[4], Camion& camion, Autobuz& autobuz, AutoturismElectric& tesla)
{
    subtitlu("2.g) Interfețe: IIncarcabil și IElectric");

    std::cout << "  void imbarca(IIncarcabil& x, int cantitate);   // lucrează cu ORICE clasă care o implementează"
              << std::endl
              << "  imbarca(camion, 8000);" << std::endl;
    imbarca(camion, 8000);
    std::cout << "  imbarca(autobuz, 35);" << std::endl;
    imbarca(autobuz, 35);
    std::cout << "  imbarca(autobuz, 20);" << std::endl;
    imbarca(autobuz, 20);

    std::cout << std::endl << "  Ce interfețe implementează fiecare vehicul? (dynamic_cast verifică tipul real, la rulare)"
              << std::endl;
    for (Vehicul* vehicul : vehicule) {
        std::ostringstream interfete;
        if (auto* incarcabil = dynamic_cast<IIncarcabil*>(vehicul)) {      // nullptr dacă nu o implementează
            interfete << "IIncarcabil (" << incarcabil->incarcatura() << "/" << incarcabil->capacitate() << " "
                      << incarcabil->unitateDeMasura() << ")";
        }
        if (auto* electric = dynamic_cast<IElectric*>(vehicul)) {
            interfete << "IElectric (baterie " << electric->nivelBaterie() << "%, autonomie " << electric->autonomie()
                      << ")";
        }
        std::cout << "    " << aliniaza(vehicul->tip(), 22) << (interfete.str().empty() ? "niciuna" : interfete.str())
                  << std::endl;
    }

    IElectric& electric = tesla;
    electric.reincarca();
    std::cout << "  IElectric& electric = tesla;  electric.reincarca();  -> baterie " << electric.nivelBaterie()
              << "%, autonomie " << electric.autonomie() << std::endl;
    camion.descarca();
    autobuz.descarca();
}

void destructorVirtual()
{
    subtitlu("2.h) De ce destructorul clasei de bază trebuie să fie virtual");

    std::cout << "  Corect:  std::unique_ptr<Vehicul> v = std::make_unique<Camion>(...);  v.reset();" << std::endl;
    std::unique_ptr<Vehicul> vehicul = std::make_unique<Camion>("B-55-NOU", 2025, 8000);
    vehicul.reset();
    std::cout << "  => ~Vehicul() e virtual, deci delete printr-un Vehicul* apelează întâi ~Camion()." << std::endl;

    std::cout << std::endl
              << "  Greșit:  exemple::JurnalFaraDestructorVirtual* jurnal = new exemple::JurnalInFisier();  delete jurnal;"
              << std::endl;
    exemple::JurnalFaraDestructorVirtual* jurnal = new exemple::JurnalInFisier();
    jurnal->scrie("scrie() e virtuală, deci ajunge la JurnalInFisier");
#ifndef ARATA_AVERTISMENTE
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdelete-non-virtual-dtor"
#endif
    delete jurnal;      // GCC: warning: deleting object of polymorphic class type ... non-virtual destructor
#ifndef ARATA_AVERTISMENTE
#pragma GCC diagnostic pop
#endif
    std::cout << "  => S-a apelat doar destructorul bazei. Fișiere rămase deschise: " << exemple::fisiereDeschise
              << " (comportament nedefinit)." << std::endl;
}

void flotaPolimorfica()
{
    subtitlu("2.i) Flota: vehicule de tipuri diferite într-un singur container (std::unique_ptr<Vehicul>)");

    Flota flota("Transport Rapid");
    flota += std::make_unique<Camion>("B-20-TIR", 2020, 15000);
    flota += std::make_unique<Autobuz>("B-30-BUS", 2021, 40);
    std::cout << "  flota += std::make_unique<Camion>(...);  flota += std::make_unique<Autobuz>(...);" << std::endl
              << "    " << flota << std::endl;

    std::cout << std::endl << "  Flota copie(\"copie\");  copie = flota;   // copy assignment: clone() pentru fiecare vehicul"
              << std::endl;
    Flota copie("copie");
    copie = flota;
    dynamic_cast<IIncarcabil&>(copie[0]).incarca(5000);
    std::cout << "  (copy constructor-ii lui Camion și Autobuz sunt generați de compilator și îl apelează pe cel"
              << std::endl
              << "   protected din Vehicul; de aceea apar doar mesajele [Vehicul] copy constructor)" << std::endl
              << "  copia are vehicule NOI, cu tipul real păstrat (Camion, Autobuz); încărcăm camionul din copie:"
              << std::endl
              << "    original: " << flota << std::endl
              << "    copie:    " << copie << std::endl;

    std::cout << std::endl << "  Flota alta(\"alta\");  alta = std::move(flota);   // move assignment: nicio copie"
              << std::endl;
    Flota alta("alta");
    alta = std::move(flota);
    std::cout << "    alta:     " << alta << std::endl << "    flota:    " << flota << std::endl
              << "  La ieșirea din funcție, flotele își distrug vehiculele (destructorii virtuali, în ordine):"
              << std::endl;
}

} // namespace

void mostenire()
{
    titlu("2. Moștenire, funcții virtuale, funcții pur virtuale, interfețe");

    ierarhia();
    ordineaConstructorilor();

    subtitlu("Vehiculele folosite în demonstrațiile 2.c - 2.g");
    Autoturism dacia("B-21-DAC", 2018, 5);
    AutoturismElectric tesla("CJ-99-EVE", 2024, 5, 60);
    Camion camion("B-10-TIR", 2019, 12000);
    Autobuz autobuz("IS-07-BUS", 2015, 50);
    Vehicul* const vehicule[4] = {&dacia, &tesla, &camion, &autobuz};

    functiiVirtuale(vehicule, camion);
    legareTimpurieSiTarzie(dacia);
    nevirtualaApeleazaVirtuala(vehicule, camion);
    claseAbstracte();
    interfete(vehicule, camion, autobuz, tesla);
    destructorVirtual();
    flotaPolimorfica();

    subtitlu("Sfârșitul demonstrației 2: se distrug vehiculele de la 2.c - 2.g (destructorii, în ordine inversă)");
}

} // namespace demo
