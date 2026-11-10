// 3. Spații de nume: literalele _km și _m sunt în transport::unitati::literale.
// Fără  using namespace transport::unitati::literale;  compilatorul nu le găsește (la fel ca "abc"s
// din biblioteca standard, care cere using namespace std::literals).

#include <transport/Distanta.hpp>
#include <transport/Literale.hpp>

int main()
{
    transport::unitati::Distanta distanta = 170_km;     // eroare: operator""_km nu e vizibil aici
}
