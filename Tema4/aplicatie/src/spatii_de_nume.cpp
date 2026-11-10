// Cerința 3: spații de nume (namespaces).

#include "demonstratii.hpp"

#include <transport/Autobuz.hpp>
#include <transport/Autoturism.hpp>
#include <transport/Camion.hpp>
#include <transport/Distanta.hpp>
#include <transport/Flota.hpp>
#include <transport/Literale.hpp>
#include <transport/Rapoarte.hpp>

#include <iostream>
#include <memory>
#include <string>

// Un nume declarat în namespace-ul GLOBAL (în afara oricărui namespace), pentru demonstrația cu ::
const std::string firma = "Transport Rapid SRL";

namespace demo {

namespace {

void organizare()
{
    subtitlu("3.a) Cum sunt grupate numele în proiect (namespace-uri imbricate, sintaxa C++17 a::b)");
    std::cout << "  transport                       biblioteca: Flota" << std::endl
              << "   ├── unitati                    Distanta, Oprire, Traseu" << std::endl
              << "   │    └── literale              operator\"\"_km, operator\"\"_m" << std::endl
              << "   ├── vehicule                   Vehicul, Autoturism, Camion, Autobuz, IIncarcabil, IElectric"
              << std::endl
              << "   └── rapoarte                   rapoarteGenerate" << std::endl
              << "        ├── consola               afiseaza(const Flota&)" << std::endl
              << "        └── csv                   afiseaza(const Flota&)   <- același nume, alt namespace" << std::endl
              << "  demo                            funcțiile aplicației (inclusiv aceasta)" << std::endl
              << "  exemple                         clasele scrise intenționat greșit" << std::endl
              << "  (anonim)                        funcții ajutătoare vizibile într-un singur fișier .cpp" << std::endl
              << "  Scrierea  namespace transport::vehicule { ... }  (C++17) e prescurtarea pentru" << std::endl
              << "            namespace transport { namespace vehicule { ... } }" << std::endl;
}

void treiFeluriDeFolosire()
{
    subtitlu("3.b) Trei feluri de a folosi un nume dintr-un namespace (ca CounterNameSpace din laborator) + alias");

    // 1. Numele complet, cu ::
    transport::unitati::Distanta distanta(12.5);
    std::cout << "  1. nume complet:        transport::unitati::Distanta distanta(12.5);   -> " << distanta << std::endl;

    // 2. using-declarație: aduce UN singur nume în blocul curent
    std::cout << "  2. using-declarație:    using transport::vehicule::Camion;   Camion camion(...);" << std::endl;
    using transport::vehicule::Camion;
    Camion camion("B-10-TIR", 2019, 12000);

    // 3. using-directivă: aduce TOATE numele din namespace în blocul curent
    std::cout << "  3. using-directivă:     using namespace transport::vehicule;   Autobuz autobuz(...);" << std::endl;
    {
        using namespace transport::vehicule;
        Autobuz autobuz("IS-07-BUS", 2015, 50);
    }

    // Alias: un nume scurt pentru un namespace lung
    std::cout << "  4. alias de namespace:  namespace tv = transport::vehicule;   tv::Autoturism autoturism(...);"
              << std::endl;
    namespace tv = transport::vehicule;
    tv::Autoturism autoturism("B-21-DAC", 2018, 5);
    std::cout
              << "=> Toate trei sunt valabile doar în blocul (funcția) în care apar. În header-e nu scriem niciodată"
              << std::endl
              << "   \"using namespace\": ar aduce numele în toate fișierele care includ header-ul." << std::endl;
}

void acelasiNumeInNamespaceuriDiferite(const transport::Flota& flota)
{
    subtitlu("3.c) Același nume în două namespace-uri: consola::afiseaza și csv::afiseaza");

    std::cout << "  transport::rapoarte::consola::afiseaza(flota);" << std::endl;
    transport::rapoarte::consola::afiseaza(flota);

    std::cout << "  transport::rapoarte::csv::afiseaza(flota);" << std::endl;
    transport::rapoarte::csv::afiseaza(flota);

    // Un alias permite schimbarea implementării dintr-un singur loc
    namespace raport = transport::rapoarte::csv;
    std::cout << "  namespace raport = transport::rapoarte::csv;   raport::afiseaza(flota);" << std::endl;
    raport::afiseaza(flota);

    std::cout << "=> Fără namespace-uri, cele două funcții afiseaza(const Flota&) n-ar putea exista în același program."
              << std::endl
              << "   Cu  using namespace consola;  ȘI  using namespace csv;  apelul afiseaza(flota) devine ambiguu"
              << std::endl
              << "   și nu compilează (make erori)." << std::endl;
}

void namespaceImpartitSiAnonim()
{
    subtitlu("3.d) Un namespace împărțit în mai multe fișiere; namespace-uri anonime");

    std::cout << "  transport::rapoarte e definit în trei locuri: Rapoarte.hpp, RaportConsola.cpp și RaportCsv.cpp."
              << std::endl
              << "  Toate blocurile  namespace transport::rapoarte { ... }  formează același namespace: variabila"
              << std::endl
              << "  transport::rapoarte::rapoarteGenerate e mărită de funcțiile din ambele fișiere -> acum "
              << transport::rapoarte::rapoarteGenerate << std::endl
              << std::endl
              << "  Separatorul diferit din cele două rapoarte (\" | \" și \",\") vine din două funcții separator()," << std::endl
              << "  fiecare într-un namespace ANONIM din fișierul ei. Au același nume, dar nu intră în conflict la"
              << std::endl
              << "  link-editare: un namespace anonim face numele vizibil doar în fișierul .cpp curent." << std::endl
              << "  (Funcțiile ajutătoare din aplicație, ca aceasta, stau tot într-un namespace anonim din demo.)"
              << std::endl;
}

void cautareDupaArgument()
{
    subtitlu("3.e) Căutarea după argument (ADL): operatorii unei clase se găsesc fără \"using\"");

    const transport::unitati::Distanta distanta(170);
    std::cout << "  std::cout << distanta;   -> " << distanta << std::endl
              << "  N-am scris nicăieri  using transport::unitati::operator<<;  Compilatorul caută funcția și în"
              << std::endl
              << "  namespace-ul tipului argumentului (transport::unitati), așa că o găsește singur. De aceea"
              << std::endl
              << "  operatorii unei clase se declară în același namespace cu ea." << std::endl;
}

void literale()
{
    subtitlu("3.f) Literale definite de utilizator, într-un namespace propriu (ca std::literals)");

    using namespace transport::unitati::literale;
    const transport::unitati::Distanta total = 170_km + 2.5_km + 800_m;
    std::cout << "  using namespace transport::unitati::literale;" << std::endl
              << "  170_km + 2.5_km + 800_m   -> " << total << std::endl
              << "  Fără using-directivă, 170_km nu compilează (make erori): literalele nu \"poluează\" alte fișiere."
              << std::endl;
}

void namespaceGlobal()
{
    subtitlu("3.g) Namespace-ul global și operatorul ::");

    const std::string firma = "variabilă locală cu același nume";
    std::cout << "  firma    -> " << firma << "   // numele local îl ascunde pe cel global" << std::endl
              << "  ::firma  -> " << ::firma << "   // :: fără nimic în față = namespace-ul global" << std::endl;
}

void rezumat()
{
    subtitlu("Rezumat cerința 3");
    std::cout << "  " << aliniaza("noțiune", 40) << "unde în proiect" << std::endl
              << "  " << aliniaza("namespace-uri imbricate (a::b)", 40) << "transport::unitati, ::vehicule, ::rapoarte"
              << std::endl
              << "  " << aliniaza("nume complet cu ::", 40) << "3.b, 3.c" << std::endl
              << "  " << aliniaza("using-declarație", 40) << "3.b; operatori.cpp, mostenire.cpp" << std::endl
              << "  " << aliniaza("using-directivă", 40) << "3.b, 3.f (literale)" << std::endl
              << "  " << aliniaza("alias de namespace", 40) << "3.b (tv), 3.c (raport)" << std::endl
              << "  " << aliniaza("același nume, namespace-uri diferite", 40) << "consola::afiseaza / csv::afiseaza"
              << std::endl
              << "  " << aliniaza("namespace împărțit în fișiere", 40) << "transport::rapoarte (3 fișiere)" << std::endl
              << "  " << aliniaza("variabilă de namespace", 40) << "transport::rapoarte::rapoarteGenerate" << std::endl
              << "  " << aliniaza("namespace anonim", 40) << "separator() în RaportConsola.cpp și RaportCsv.cpp"
              << std::endl
              << "  " << aliniaza("ADL", 40) << "std::cout << distanta (3.e)" << std::endl
              << "  " << aliniaza("namespace global ::", 40) << "::firma (3.g)" << std::endl;
}

} // namespace

void spatiiDeNume()
{
    titlu("3. Spații de nume (namespaces)");

    organizare();
    treiFeluriDeFolosire();

    subtitlu("Flota folosită în 3.c");
    transport::Flota flota("Transport Rapid");
    flota += std::make_unique<transport::vehicule::Camion>("B-20-TIR", 2020, 15000);
    flota += std::make_unique<transport::vehicule::Autobuz>("B-30-BUS", 2021, 40);
    flota += std::make_unique<transport::vehicule::Autoturism>("B-21-DAC", 2018, 5);

    acelasiNumeInNamespaceuriDiferite(flota);
    namespaceImpartitSiAnonim();
    cautareDupaArgument();
    literale();
    namespaceGlobal();
    rezumat();

    subtitlu("Sfârșitul demonstrației 3");
}

} // namespace demo
