// Cerința 1: supraîncărcarea operatorilor (obligatoriu: copy și move assignment).

#include "demonstratii.hpp"

#include <transport/Distanta.hpp>
#include <transport/Traseu.hpp>

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

// Folosim doar numele de care avem nevoie (using-declarații, nu "using namespace")
using transport::unitati::Distanta;
using transport::unitati::Oprire;
using transport::unitati::Traseu;

// Verificări la compilare: dacă vreuna ar fi falsă, programul nu s-ar compila
static_assert(std::is_same_v<decltype(std::declval<Traseu&>() = std::declval<const Traseu&>()), Traseu&>,
              "copy assignment întoarce Traseu&");
static_assert(std::is_same_v<decltype(std::declval<Traseu&>() = std::declval<Traseu&&>()), Traseu&>,
              "move assignment întoarce Traseu&");
static_assert(std::is_nothrow_move_assignable_v<Traseu>, "move assignment e noexcept");
static_assert(!std::is_convertible_v<double, Distanta>, "constructorul explicit: 5.0 nu devine Distanta implicit");
static_assert(!std::is_convertible_v<Traseu, bool> && std::is_constructible_v<bool, Traseu>,
              "operator bool explicit: merge în if (traseu), dar nu în bool b = traseu;");

namespace demo {

namespace {

// Un traseu construit într-o funcție și întors prin valoare (un obiect temporar)
Traseu traseuSpreMare()
{
    Traseu traseu("spre mare");
    traseu += Oprire{"București", Distanta()};
    traseu += Oprire{"Constanța", Distanta(225)};
    return traseu;
}

void operatoriDistanta()
{
    subtitlu("1.a) Distanta: operatori membri și operatori prieteni (friend)");

    const Distanta a(120.5);
    const Distanta b(49.5);
    auto linie = [](const std::string& expresie, const Distanta& rezultat, const std::string& comentariu) {
        std::ostringstream text;
        text << rezultat;
        std::cout << "  " << expresie << " = " << aliniaza(text.str(), 10) << comentariu << std::endl;
    };
    std::cout << "  a = " << a << ", b = " << b << std::endl;
    linie("a + b", a + b, "// membru:  a.operator+(b)");
    linie("a - b", a - b, "// membru:  a.operator-(b)");
    linie("a * 2", a * 2, "// membru:  a.operator*(2)");
    linie("2 * a", 2 * a, "// friend:  operator*(2, a), în stânga e un număr");
    std::cout
              << std::boolalpha << "  a < b: " << (a < b) << ",  a > b: " << (a > b) << ",  a == Distanta(120.5): "
              << (a == Distanta(120.5)) << std::noboolalpha << std::endl;

    Distanta total;
    (total += a) += b;
    std::cout << "  (total += a) += b;  -> total = " << total << "   // += întoarce *this, deci se înlănțuie"
              << std::endl
              << "  std::cout << a;     // friend: operator<<(std::cout, a), în stânga e un std::ostream" << std::endl
              << "=> Un operator e membru când operandul din stânga e obiectul clasei. Când în stânga e alt tip"
              << std::endl
              << "   (2 * a, std::cout << a), operatorul e o funcție liberă, declarată friend ca să vadă metri_."
              << std::endl;
}

void operatoriTraseu()
{
    subtitlu("1.b) Traseu: +=, [], +, ==, conversia la bool și <<");

    Traseu tur("tur");
    (tur += Oprire{"București", Distanta()}) += Oprire{"Pitești", Distanta(125)};
    tur += Oprire{"Sibiu", Distanta(155)};
    std::cout << "  (tur += București) += Pitești;  tur += Sibiu;" << std::endl << "    " << tur << std::endl;

    std::cout << "  tur[1].oras = " << tur[1].oras << "            // operator[] întoarce Oprire&" << std::endl;
    tur[2].deLaPrecedenta += Distanta(4.5);
    std::cout << "  tur[2].deLaPrecedenta += 4.5 km;  // modificare prin referință" << std::endl
              << "    " << tur << std::endl;
    const Traseu& doarCitire = tur;
    std::cout << "  doarCitire[0].oras = " << doarCitire[0].oras << "   // varianta const a lui operator[]" << std::endl;
    try {
        std::cout << tur[7].oras;
    } catch (const std::out_of_range& eroare) {
        std::cout << "  tur[7] -> excepție: " << eroare.what() << std::endl;
    }

    Traseu retur("retur");
    retur += Oprire{"Sibiu", Distanta()};
    retur += Oprire{"Brașov", Distanta(142)};
    retur += Oprire{"București", Distanta(166)};
    std::cout << std::endl << "  Traseu complet = tur + retur;   // traseu NOU; Sibiu nu se repetă" << std::endl;
    Traseu complet = tur + retur;
    std::cout << "    " << complet << std::endl;

    Traseu aceleasiOpriri("alt nume");
    aceleasiOpriri += Oprire{"Sibiu", Distanta()};
    aceleasiOpriri += Oprire{"Brașov", Distanta(142)};
    aceleasiOpriri += Oprire{"București", Distanta(166)};
    std::cout << std::boolalpha << "  retur == aceleasiOpriri: " << (retur == aceleasiOpriri)
              << " (numele nu contează),  tur != retur: " << (tur != retur) << std::noboolalpha << std::endl;

    Traseu gol("gol");
    std::cout << "  if (gol) ...  -> " << (gol ? "are opriri" : "nu are opriri")
              << "     // explicit operator bool()" << std::endl;
}

void copyAssignment()
{
    subtitlu("1.c) Copy assignment: destinatie = sursa;  (copie în adâncime, cu copy and swap)");

    Traseu original("original");
    original += Oprire{"București", Distanta()};
    original += Oprire{"Brașov", Distanta(166)};
    Traseu copie("copie");
    copie += Oprire{"Iași", Distanta()};

    const int alocariInainte = Traseu::alocari();
    std::cout << "  copie = original;" << std::endl;
    copie = original;
    std::cout << "  Tablouri alocate: " << Traseu::alocari() - alocariInainte
              << " (copia are tabloul ei; tabloul vechi al copiei a fost șters)" << std::endl;

    copie[1].oras = "Sinaia";
    std::cout << "  copie[1].oras = \"Sinaia\";" << std::endl
              << "    original: " << original << std::endl
              << "    copie:    " << copie << "   <- originalul a rămas neschimbat" << std::endl
              << "  (și numele se copiază: operator= copiază TOT obiectul, de aceea copia se numește tot \"original\")"
              << std::endl;

    std::cout << std::endl << "  a = b = original;   // operator= întoarce Traseu&, deci se înlănțuie ca la int" << std::endl;
    Traseu a("a");
    Traseu b("b");
    a = b = original;
    std::cout << "    a: " << a << std::endl << "    b: " << b << std::endl;

    std::cout << std::endl << "  trasee[i] = trasee[j], cu i == j (autoatribuire ascunsă):" << std::endl;
    Traseu trasee[1] = {Traseu("unic")};
    trasee[0] += Oprire{"Cluj", Distanta()};
    trasee[0] += Oprire{"Oradea", Distanta(152)};
    const std::size_t i = 0;
    const std::size_t j = 0;
    trasee[i] = trasee[j];
    std::cout << "    " << trasee[0] << "   <- intact" << std::endl;
}

void moveAssignment()
{
    subtitlu("1.d) Move assignment: destinatie = std::move(sursa);  (preia tabloul, fără copiere)");

    Traseu sursa("sursa");
    sursa += Oprire{"Timișoara", Distanta()};
    sursa += Oprire{"Arad", Distanta(57)};
    sursa += Oprire{"Oradea", Distanta(117)};
    Traseu destinatie("destinatie");
    destinatie += Oprire{"Galați", Distanta()};

    const int alocariInainte = Traseu::alocari();
    std::cout << "  destinatie = std::move(sursa);" << std::endl;
    destinatie = std::move(sursa);
    std::cout << "  Tablouri alocate: " << Traseu::alocari() - alocariInainte << std::endl
              << "    destinatie: " << destinatie << "   <- a preluat tabloul sursei" << std::endl
              << "    sursa:      " << sursa << "   <- goală, dar validă" << std::endl;

    std::cout << std::endl << "  t = traseuSpreMare();   // dreapta e un obiect temporar => move assignment, fără std::move"
              << std::endl;
    Traseu t("t");
    t = traseuSpreMare();
    std::cout << "    t: " << t << std::endl;
}

void rezumat()
{
    subtitlu("Rezumat: operatorii supraîncărcați în proiect");
    std::cout << "  " << aliniaza("operator", 26) << aliniaza("clasa", 11) << "fel" << std::endl
              << "  " << aliniaza("=  (copy și move)", 26) << aliniaza("Traseu", 11) << "membru (obligatoriu membru)"
              << std::endl
              << "  " << aliniaza("+=  -=  *=", 26) << aliniaza("Distanta", 11) << "membru, întorc *this" << std::endl
              << "  " << aliniaza("+  -  * (Distanta, nr)", 26) << aliniaza("Distanta", 11) << "membru, const"
              << std::endl
              << "  " << aliniaza("* (nr, Distanta)", 26) << aliniaza("Distanta", 11) << "friend (stânga e un număr)"
              << std::endl
              << "  " << aliniaza("==  !=  <  >  <=  >=", 26) << aliniaza("Distanta", 11) << "membru" << std::endl
              << "  " << aliniaza("<<", 26) << aliniaza("ambele", 11) << "friend (stânga e std::ostream)" << std::endl
              << "  " << aliniaza("+=  +  ==  !=", 26) << aliniaza("Traseu", 11) << "membru" << std::endl
              << "  " << aliniaza("[] (normal și const)", 26) << aliniaza("Traseu", 11) << "membru (obligatoriu membru)"
              << std::endl
              << "  " << aliniaza("explicit operator bool", 26) << aliniaza("Traseu", 11) << "membru, de conversie"
              << std::endl
              << "  " << aliniaza("==  !=", 26) << aliniaza("Oprire", 11) << "funcție liberă (struct public)"
              << std::endl;
}

} // namespace

void operatori()
{
    titlu("1. Supraîncărcarea operatorilor");

    operatoriDistanta();
    operatoriTraseu();
    copyAssignment();
    moveAssignment();
    rezumat();
}

} // namespace demo
