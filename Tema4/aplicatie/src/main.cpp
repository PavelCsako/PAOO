#include "demonstratii.hpp"

#include <iostream>
#include <string>

namespace demo {

void titlu(const std::string& text)
{
    std::cout << std::endl
              << "======================================================================" << std::endl
              << " " << text << std::endl
              << "======================================================================" << std::endl;
}

void subtitlu(const std::string& text)
{
    std::cout << std::endl << "--- " << text << std::endl;
}

} // namespace demo

int main()
{
    std::cout << "PAOO - Tema 4 (lucrarea 7): aplicație demonstrativă pentru o firmă de transport" << std::endl
              << "  1. supraîncărcarea operatorilor (inclusiv copy și move assignment)" << std::endl
              << "  2. moștenire, funcții virtuale, funcții pur virtuale, interfețe" << std::endl
              << "  3. spații de nume (namespaces)" << std::endl;

    demo::operatori();
    demo::mostenire();
    demo::spatiiDeNume();

    return 0;
}
