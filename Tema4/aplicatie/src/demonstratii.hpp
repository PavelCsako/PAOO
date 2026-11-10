#ifndef DEMONSTRATII_HPP
#define DEMONSTRATII_HPP

#include <cstddef>
#include <string>

// Toate funcțiile aplicației stau în namespace-ul "demo", separat de biblioteca "transport".
namespace demo {

// Câte o funcție pentru fiecare cerință a temei
void operatori();       // 1. supraîncărcarea operatorilor (operatori.cpp)
void mostenire();       // 2. moștenire, funcții virtuale și pur virtuale, interfețe (mostenire.cpp)
void spatiiDeNume();    // 3. spații de nume (spatii_de_nume.cpp)

// Utilitare pentru afișare (main.cpp)
void titlu(const std::string& text);
void subtitlu(const std::string& text);

///\brief Completează textul cu spații până la `latime` caractere afișate.
/// (std::setw numără octeți, iar literele cu diacritice ocupă 2 octeți în UTF-8.)
inline std::string aliniaza(const std::string& text, std::size_t latime)
{
    std::size_t caractere = 0;
    for (unsigned char octet : text) {
        if ((octet & 0xC0) != 0x80) {   // octeții de continuare UTF-8 nu sunt caractere noi
            ++caractere;
        }
    }
    return caractere >= latime ? text : text + std::string(latime - caractere, ' ');
}

} // namespace demo

#endif // DEMONSTRATII_HPP
