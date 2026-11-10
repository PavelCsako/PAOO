#include <transport/Traseu.hpp>

#include <algorithm>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

namespace transport::unitati {

namespace {

int& contorAlocari()
{
    static int alocari = 0;
    return alocari;
}

// Alocă un tablou de opriri și numără alocarea (ca să se vadă că mutarea nu alocă nimic)
std::unique_ptr<Oprire[]> alocaOpriri(std::size_t cate)
{
    ++contorAlocari();
    return std::unique_ptr<Oprire[]>(new Oprire[cate]);
}

} // namespace

bool operator==(const Oprire& a, const Oprire& b)
{
    return a.oras == b.oras && a.deLaPrecedenta == b.deLaPrecedenta;
}

bool operator!=(const Oprire& a, const Oprire& b)
{
    return !(a == b);
}

// ---------------------------------------------------------------------------
// Constructori și destructor
// ---------------------------------------------------------------------------

Traseu::Traseu(const std::string& nume)
    : nume_(nume)
    , opriri_(nullptr)
    , numar_(0)
    , capacitate_(0)
{
    std::cout << "    [Traseu] constructor: " << nume_ << std::endl;
}

Traseu::Traseu(const Traseu& altul)
    : nume_(altul.nume_)
    , opriri_(nullptr)
    , numar_(0)
    , capacitate_(0)
{
    if (altul.numar_ > 0) {
        std::unique_ptr<Oprire[]> copie = alocaOpriri(altul.numar_);
        std::copy(altul.opriri_, altul.opriri_ + altul.numar_, copie.get());
        opriri_ = copie.release();              // abia acum, după ce copierea a reușit
        numar_ = altul.numar_;
        capacitate_ = altul.numar_;
    }
    std::cout << "    [Traseu] copy constructor: " << nume_ << " (" << numar_ << " opriri copiate)" << std::endl;
}

Traseu::Traseu(Traseu&& altul) noexcept
    : nume_(std::move(altul.nume_))
    , opriri_(altul.opriri_)                    // preluăm tabloul, fără să copiem opririle
    , numar_(altul.numar_)
    , capacitate_(altul.capacitate_)
{
    altul.opriri_ = nullptr;                    // sursa rămâne goală, dar validă
    altul.numar_ = 0;
    altul.capacitate_ = 0;
    std::cout << "    [Traseu] move constructor: " << nume_ << std::endl;
}

Traseu::~Traseu()
{
    std::cout << "    [Traseu] destructor: " << (nume_.empty() ? "(mutat)" : nume_) << std::endl;
    delete[] opriri_;
}

// ---------------------------------------------------------------------------
// Operatorii de atribuire (obligatorii în temă)
// ---------------------------------------------------------------------------

// Copy assignment, cu "copy and swap":
//   1. copia se face ÎNAINTE de a modifica *this (dacă aruncă, *this rămâne neatins);
//   2. swap nu poate eșua;
//   3. la ieșire, "copie" distruge datele VECHI ale lui *this.
// E corect și la autoatribuire (a = a): copia se face dintr-un obiect încă intact.
Traseu& Traseu::operator=(const Traseu& altul)
{
    std::cout << "    [Traseu] operator=(const Traseu&): copy assignment" << std::endl;
    Traseu copie(altul);
    swap(copie);
    return *this;                               // ca la int: a = b = c
}

// Move assignment: eliberăm tabloul propriu, îl preluăm pe al sursei, golim sursa.
Traseu& Traseu::operator=(Traseu&& altul) noexcept
{
    std::cout << "    [Traseu] operator=(Traseu&&): move assignment" << std::endl;
    if (this != &altul) {                       // a = std::move(a) nu trebuie să șteargă nimic
        delete[] opriri_;
        opriri_ = altul.opriri_;
        numar_ = altul.numar_;
        capacitate_ = altul.capacitate_;
        nume_ = std::move(altul.nume_);
        altul.opriri_ = nullptr;
        altul.numar_ = 0;
        altul.capacitate_ = 0;
    }
    return *this;
}

// ---------------------------------------------------------------------------
// Ceilalți operatori
// ---------------------------------------------------------------------------

Traseu& Traseu::operator+=(const Oprire& oprire)
{
    if (numar_ == capacitate_) {
        maresteCapacitatea();
    }
    opriri_[numar_] = oprire;
    ++numar_;
    return *this;                               // permite: (traseu += a) += b;
}

Traseu Traseu::operator+(const Traseu& continuare) const
{
    Traseu rezultat(*this);                     // copie a primului traseu
    rezultat.nume_ = nume_ + " + " + continuare.nume_;

    // Dacă al doilea traseu începe din orașul în care se termină primul, nu repetăm orașul
    std::size_t start = 0;
    if (numar_ > 0 && continuare.numar_ > 0 && opriri_[numar_ - 1].oras == continuare.opriri_[0].oras) {
        start = 1;
    }
    for (std::size_t i = start; i < continuare.numar_; ++i) {
        rezultat += continuare.opriri_[i];      // refolosim +=
    }
    return rezultat;
}

Oprire& Traseu::operator[](std::size_t index)
{
    if (index >= numar_) {
        throw std::out_of_range("Traseu " + nume_ + ": nu există oprirea " + std::to_string(index));
    }
    return opriri_[index];
}

const Oprire& Traseu::operator[](std::size_t index) const
{
    if (index >= numar_) {
        throw std::out_of_range("Traseu " + nume_ + ": nu există oprirea " + std::to_string(index));
    }
    return opriri_[index];
}

bool Traseu::operator==(const Traseu& altul) const
{
    // Două trasee sunt egale dacă au aceleași opriri; numele nu contează
    return numar_ == altul.numar_ && std::equal(opriri_, opriri_ + numar_, altul.opriri_);
}

bool Traseu::operator!=(const Traseu& altul) const
{
    return !(*this == altul);
}

Traseu::operator bool() const
{
    return numar_ > 0;
}

std::ostream& operator<<(std::ostream& iesire, const Traseu& traseu)
{
    iesire << (traseu.nume_.empty() ? "(mutat)" : traseu.nume_) << ": ";
    if (traseu.numar_ == 0) {
        return iesire << "(fără opriri)";
    }
    for (std::size_t i = 0; i < traseu.numar_; ++i) {
        if (i > 0) {
            iesire << " -(" << traseu.opriri_[i].deLaPrecedenta << ")-> ";
        }
        iesire << traseu.opriri_[i].oras;
    }
    return iesire << "  | total " << traseu.lungime();
}

// ---------------------------------------------------------------------------
// Funcții obișnuite
// ---------------------------------------------------------------------------

const std::string& Traseu::nume() const
{
    return nume_;
}

std::size_t Traseu::numarOpriri() const
{
    return numar_;
}

Distanta Traseu::lungime() const
{
    Distanta total;
    for (std::size_t i = 0; i < numar_; ++i) {
        total += opriri_[i].deLaPrecedenta;
    }
    return total;
}

void Traseu::swap(Traseu& altul) noexcept
{
    using std::swap;
    swap(nume_, altul.nume_);
    swap(opriri_, altul.opriri_);
    swap(numar_, altul.numar_);
    swap(capacitate_, altul.capacitate_);
}

int Traseu::alocari()
{
    return contorAlocari();
}

void Traseu::maresteCapacitatea()
{
    const std::size_t capacitateNoua = capacitate_ == 0 ? 4 : capacitate_ * 2;
    std::unique_ptr<Oprire[]> tablouNou = alocaOpriri(capacitateNoua);
    std::move(opriri_, opriri_ + numar_, tablouNou.get());
    delete[] opriri_;
    opriri_ = tablouNou.release();
    capacitate_ = capacitateNoua;
}

} // namespace transport::unitati
