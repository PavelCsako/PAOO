#ifndef TRANSPORT_TRASEU_HPP
#define TRANSPORT_TRASEU_HPP

#include <transport/Distanta.hpp>

#include <cstddef>
#include <iosfwd>
#include <string>

namespace transport::unitati {

///\brief O oprire de pe traseu: orașul și distanța față de oprirea anterioară (0 pentru prima).
struct Oprire
{
    std::string oras;
    Distanta deLaPrecedenta;
};

// Operator liber (nu e nevoie de friend: membrii unui struct sunt publici)
bool operator==(const Oprire& a, const Oprire& b);
bool operator!=(const Oprire& a, const Oprire& b);

///\brief Un traseu: un nume și un șir de opriri, ținut într-un tablou alocat pe heap.
///
/// Pentru că deține memorie, Traseu își scrie singur constructorii de copiere/mutare,
/// destructorul și, mai ales, operatorii de ATRIBUIRE (cerința obligatorie a temei):
///   - copy assignment:  traseu = altTraseu;              (copie în adâncime, copy and swap)
///   - move assignment:  traseu = std::move(altTraseu);   (preia tabloul, fără alocare)
/// În plus supraîncarcă: += (adaugă o oprire), + (lipește două trasee), [] (accesul la o oprire),
/// == și != (aceleași opriri), conversia explicită la bool (are opriri?) și << (afișare).
class Traseu
{
public:
    explicit Traseu(const std::string& nume);

    Traseu(const Traseu& altul);                        // copy constructor

    Traseu(Traseu&& altul) noexcept;                    // move constructor

    ~Traseu();

public:
    Traseu& operator=(const Traseu& altul);             // copy assignment
    Traseu& operator=(Traseu&& altul) noexcept;         // move assignment

    Traseu& operator+=(const Oprire& oprire);           // adaugă o oprire la final

    Traseu operator+(const Traseu& continuare) const;   // traseu nou: opririle lui *this, apoi ale continuării

    Oprire& operator[](std::size_t index);              // poate fi și modificată: traseu[1].oras = "..."
    const Oprire& operator[](std::size_t index) const;  // varianta pentru trasee const

    bool operator==(const Traseu& altul) const;         // aceleași opriri, în aceeași ordine
    bool operator!=(const Traseu& altul) const;

    explicit operator bool() const;                     // if (traseu) ... : are cel puțin o oprire?

    friend std::ostream& operator<<(std::ostream& iesire, const Traseu& traseu);

public:
    const std::string& nume() const;

    std::size_t numarOpriri() const;

    Distanta lungime() const;                           // suma distanțelor dintre opriri

    void swap(Traseu& altul) noexcept;

    static int alocari();                               // câte tablouri de opriri s-au alocat cu new[]

private:
    void maresteCapacitatea();

private:
    std::string nume_;
    Oprire* opriri_;                                    // tablou pe heap, deținut de traseu
    std::size_t numar_;                                 // câte opriri sunt folosite
    std::size_t capacitate_;                            // câte încap în tablou
};

} // namespace transport::unitati

#endif // TRANSPORT_TRASEU_HPP
