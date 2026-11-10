#ifndef EXEMPLE_MOSTENIRE_HPP
#define EXEMPLE_MOSTENIRE_HPP

// Cerința 2: exemplul GREȘIT. O clasă de bază polimorfică (are funcții virtuale) al cărei destructor
// NU e virtual. Ștergerea unui obiect derivat printr-un pointer la bază apelează doar destructorul
// bazei: destructorul derivatei nu rulează, iar resursa ei rămâne deschisă (comportament nedefinit).
// Corect (ca în Vehicul, IIncarcabil, IElectric, Shape din laborator): virtual ~Baza() = default;

#include <iostream>
#include <string>

namespace exemple {

inline int fisiereDeschise = 0;     // câte "fișiere" au deschis jurnalele și n-au închis încă

class JurnalFaraDestructorVirtual
{
public:
    JurnalFaraDestructorVirtual()
    {
        std::cout << "    [JurnalFaraDestructorVirtual] constructor" << std::endl;
    }

    ~JurnalFaraDestructorVirtual()  // GREȘIT: lipsește "virtual"
    {
        std::cout << "    [JurnalFaraDestructorVirtual] destructor" << std::endl;
    }

    virtual void scrie(const std::string& mesaj)
    {
        std::cout << "    [jurnal] " << mesaj << std::endl;
    }
};

class JurnalInFisier : public JurnalFaraDestructorVirtual
{
public:
    JurnalInFisier()
    {
        ++fisiereDeschise;
        std::cout << "    [JurnalInFisier] constructor: deschide fișierul jurnal.txt" << std::endl;
    }

    ~JurnalInFisier()
    {
        --fisiereDeschise;
        std::cout << "    [JurnalInFisier] destructor: închide fișierul jurnal.txt" << std::endl;
    }

    void scrie(const std::string& mesaj) override
    {
        std::cout << "    [jurnal.txt] " << mesaj << std::endl;
    }
};

} // namespace exemple

#endif // EXEMPLE_MOSTENIRE_HPP
