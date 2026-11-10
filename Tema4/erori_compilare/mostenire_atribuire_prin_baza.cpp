// 2. Moștenire și operatorul de atribuire: Vehicul are operator= șters (= delete).
// O atribuire prin referințe la bază ar copia doar partea de Vehicul (numărul, anul, kilometrajul)
// și ar lăsa neschimbată partea de Camion: un obiect pe jumătate copiat ("slicing").
// Copierea polimorfică se face cu clone(), ca în Flota.

#include <transport/Autobuz.hpp>
#include <transport/Camion.hpp>
#include <transport/Vehicul.hpp>

int main()
{
    transport::vehicule::Camion camion("B-10-TIR", 2019, 12000);
    transport::vehicule::Autobuz autobuz("IS-07-BUS", 2015, 50);

    transport::vehicule::Vehicul& primul = camion;
    transport::vehicule::Vehicul& alDoilea = autobuz;

    primul = alDoilea;              // eroare: operator= e șters în Vehicul
}
