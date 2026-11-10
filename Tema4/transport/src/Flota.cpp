#include <transport/Flota.hpp>

#include <iostream>
#include <stdexcept>
#include <utility>

namespace transport {

Flota::Flota(const std::string& nume)
    : nume_(nume)
    , vehicule_()
{
    std::cout << "    [Flota] constructor: " << nume_ << std::endl;
}

Flota::Flota(const Flota& alta)
    : nume_(alta.nume_)
    , vehicule_()
{
    std::cout << "    [Flota] copy constructor: " << nume_ << " (fiecare vehicul se copiază cu clone())" << std::endl;
    vehicule_.reserve(alta.vehicule_.size());
    for (const auto& vehicul : alta.vehicule_) {
        vehicule_.push_back(vehicul->clone());      // virtuală: Camion::clone(), Autobuz::clone() ...
    }
}

Flota::Flota(Flota&& alta) noexcept
    : nume_(std::move(alta.nume_))
    , vehicule_(std::move(alta.vehicule_))
{
    std::cout << "    [Flota] move constructor: " << nume_ << std::endl;
}

Flota::~Flota()
{
    // Destructorul lui std::vector distruge fiecare unique_ptr, care face delete printr-un Vehicul*.
    // Pentru că ~Vehicul() e virtual, se apelează întâi destructorul tipului real.
    std::cout << "    [Flota] destructor: " << (nume_.empty() ? "(mutată)" : nume_) << ", " << vehicule_.size()
              << " vehicule" << std::endl;
}

Flota& Flota::operator=(const Flota& alta)
{
    std::cout << "    [Flota] operator=(const Flota&): copy assignment" << std::endl;
    Flota copie(alta);                              // dacă un clone() aruncă, *this rămâne neatins
    swap(copie);
    return *this;
}

Flota& Flota::operator=(Flota&& alta) noexcept
{
    std::cout << "    [Flota] operator=(Flota&&): move assignment" << std::endl;
    if (this != &alta) {
        nume_ = std::move(alta.nume_);
        vehicule_ = std::move(alta.vehicule_);      // vehiculele vechi ale lui *this sunt distruse
        alta.vehicule_.clear();
    }
    return *this;
}

Flota& Flota::operator+=(std::unique_ptr<vehicule::Vehicul> vehicul)
{
    vehicule_.push_back(std::move(vehicul));
    return *this;
}

vehicule::Vehicul& Flota::operator[](std::size_t index)
{
    if (index >= vehicule_.size()) {
        throw std::out_of_range("Flota " + nume_ + ": nu există vehiculul " + std::to_string(index));
    }
    return *vehicule_[index];
}

const vehicule::Vehicul& Flota::operator[](std::size_t index) const
{
    if (index >= vehicule_.size()) {
        throw std::out_of_range("Flota " + nume_ + ": nu există vehiculul " + std::to_string(index));
    }
    return *vehicule_[index];
}

std::ostream& operator<<(std::ostream& iesire, const Flota& flota)
{
    iesire << "flota " << (flota.nume_.empty() ? "(mutată)" : flota.nume_) << ", " << flota.vehicule_.size()
           << " vehicule";
    for (const auto& vehicul : flota.vehicule_) {
        iesire << std::endl << "      - " << vehicul->descriere();      // descriere() e virtuală
    }
    return iesire;
}

const std::string& Flota::nume() const
{
    return nume_;
}

std::size_t Flota::marime() const
{
    return vehicule_.size();
}

void Flota::swap(Flota& alta) noexcept
{
    using std::swap;
    swap(nume_, alta.nume_);
    swap(vehicule_, alta.vehicule_);
}

} // namespace transport
