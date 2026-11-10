# Tema 4 (lucrarea 7) – operatori, moștenire, spații de nume

Aplicație demonstrativă C++ pentru o firmă de transport, construită cu CMake, cu aceeași structură ca temele anterioare:

1. **transport**: bibliotecă statică (`libtransport.a`) cu header-ele în `inc/transport/` și sursele în `src/`
2. **aplicatie**: executabilul demonstrativ, care leagă biblioteca
3. **erori_compilare** (opțional): cod care **nu trebuie** să compileze, verificat cu `make erori`

| Cerință | Unde | Commit |
|---|---|---|
| 1. Supraîncărcarea operatorilor (obligatoriu copy + move assignment) | `transport::unitati::Distanta`, `transport::unitati::Traseu`, `aplicatie/src/operatori.cpp` | 1 |
| 2. Moștenire, funcții virtuale, funcții pur virtuale, interfețe (minim 2 subclase) | `transport::vehicule::*`, `transport::Flota`, `aplicatie/src/mostenire.cpp` | 2 |
| 3. Spații de nume | `transport::rapoarte::consola` / `::csv`, `transport::unitati::literale`, `aplicatie/src/spatii_de_nume.cpp` | 3 |

## Structura

```
Tema4/
├── CMakeLists.txt                     # soluția: add_subdirectory(transport / aplicatie / erori_compilare)
├── transport/                         # proiectul 1: biblioteca statică
│   ├── CMakeLists.txt
│   ├── inc/transport/
│   │   ├── Distanta.hpp               # operatori membri (+ - * += == < ...) și friend (2 * d, <<)
│   │   ├── Traseu.hpp                 # copy/move assignment, +=, +, [], ==, explicit operator bool, <<
│   │   ├── Vehicul.hpp                # clasa de bază ABSTRACTĂ (funcții pur virtuale, virtuale, nevirtuale)
│   │   ├── Autoturism.hpp             # subclasa 1
│   │   ├── AutoturismElectric.hpp     # derivată din Autoturism (final) + interfața IElectric
│   │   ├── Camion.hpp                 # subclasa 2 + interfața IIncarcabil
│   │   ├── Autobuz.hpp                # subclasa 3 + interfața IIncarcabil
│   │   ├── IIncarcabil.hpp            # interfață
│   │   ├── IElectric.hpp              # interfață
│   │   ├── Flota.hpp                  # container polimorfic; copy/move assignment cu clone()
│   │   ├── Rapoarte.hpp               # transport::rapoarte::consola și ::csv, ambele cu afiseaza()
│   │   └── Literale.hpp               # transport::unitati::literale: 170_km, 800_m
│   └── src/  (implementările; RaportConsola.cpp și RaportCsv.cpp continuă namespace-ul transport::rapoarte)
├── aplicatie/                         # proiectul 2: aplicația demonstrativă
│   ├── CMakeLists.txt
│   └── src/
│       ├── main.cpp
│       ├── demonstratii.hpp           # declarațiile din namespace-ul demo
│       ├── operatori.cpp              # cerința 1
│       ├── mostenire.cpp              # cerința 2
│       ├── exemple_mostenire.hpp      # exemplul greșit: destructor nevirtual
│       └── spatii_de_nume.cpp         # cerința 3
└── erori_compilare/                   # proiectul 3: exemple care NU compilează (make erori)
```

## Build și rulare

```bash
cd Tema4
mkdir -p build && cd build
cmake ..
make
./aplicatie/aplicatie
make erori                              # erorile de compilare intenționate
cmake -DARATA_AVERTISMENTE=ON .. && make   # avertismentul GCC pentru exemplul cu destructor nevirtual
```

`valgrind --leak-check=full ./aplicatie/aplicatie` raportează `All heap blocks were freed` și `0 errors`.
Proiectul compilează fără avertismente cu GCC și clang (`-Wall -Wextra -pedantic`).

## 1. Supraîncărcarea operatorilor

`Distanta` (o distanță păstrată în metri) arată diferența dintre operatorii **membri** și cei **prieteni**, ca `Point`
din laborator:

| Operator | Fel | De ce |
|---|---|---|
| `+=` `-=` `*=` | membru, întoarce `*this` | modifică obiectul; `(total += a) += b` merge ca la `int` |
| `+` `-` `*` (`a * 2`) | membru `const` | întoarce o distanță nouă, scris cu ajutorul lui `+=` |
| `==` `!=` `<` `>` `<=` `>=` | membru | toate se reduc la `==` și `<` |
| `*` (`2 * a`) | `friend` | operandul din stânga e un număr, nu o `Distanta` |
| `<<` | `friend` | operandul din stânga e `std::ostream` |

`Traseu` deține un tablou de opriri alocat cu `new[]`, deci își scrie singur funcțiile speciale:

| Operator | Ce face |
|---|---|
| `operator=(const Traseu&)` **copy assignment** | copie în adâncime cu *copy and swap*: corect la autoatribuire și dacă apare o excepție; întoarce `*this` |
| `operator=(Traseu&&)` **move assignment** | eliberează tabloul propriu, îl preia pe al sursei fără alocare, golește sursa; `noexcept` |
| `+=` | adaugă o oprire (tabloul crește la nevoie) |
| `+` | traseu nou: opririle primului, apoi ale celui de-al doilea (orașul comun nu se repetă) |
| `[]` și `[] const` | acces la o oprire, cu verificarea indicelui (`std::out_of_range`) |
| `==` `!=` | aceleași opriri, în aceeași ordine |
| `explicit operator bool` | `if (traseu)`: are opriri? (dar `bool b = traseu;` nu compilează) |
| `<<` (`friend`) | `tur: București -(125 km)-> Pitești -(155 km)-> Sibiu  | total 280 km` |

Programul numără tablourile alocate: `copie = original;` alocă unul, iar `destinatie = std::move(sursa);` niciunul.
`make erori` arată că `operator=` nu poate fi funcție liberă (`must be a non-static member function`) și că
conversiile `explicit` nu se fac implicit.

## 2. Moștenire, funcții virtuale, funcții pur virtuale, interfețe

```
Vehicul                      clasă abstractă: tip(), costPeKm(), clone() = 0; ~Vehicul() virtual
 ├── Autoturism              subclasa 1
 │    └── AutoturismElectric final; + interfața IElectric
 ├── Camion                  subclasa 2; + interfața IIncarcabil
 └── Autobuz                 subclasa 3; + interfața IIncarcabil
IIncarcabil, IElectric       interfețe: doar funcții pur virtuale + destructor virtual
```

| Ce arată programul | Unde |
|---|---|
| Moștenire publică (IS-A), argumentele trimise constructorului bazei în lista de inițializare; construcția bază → derivată, distrugerea invers | 2.b |
| Funcții virtuale: prin `Vehicul*` și `Vehicul&` se apelează `tip()`, `costPeKm()`, `descriere()` ale tipului real (late binding); `override` | 2.c |
| Funcția nevirtuală `eticheta()`, redefinită în `Autoturism`: prin `Vehicul*` se apelează versiunea din bază (early binding) | 2.d |
| `costDrum()` e nevirtuală, dar apelează `costPeKm()`, virtuală: același traseu costă diferit pentru fiecare vehicul | 2.e |
| Funcții pur virtuale, clase abstracte: `Vehicul` nu se poate instanția, o derivată incompletă rămâne abstractă | 2.f, `make erori` |
| Interfețe: `imbarca(IIncarcabil&, ...)` merge pentru `Camion` și `Autobuz`; `dynamic_cast` află ce interfețe implementează fiecare vehicul | 2.g |
| Destructor virtual: corect cu `Vehicul`; greșit cu `exemple::JurnalFaraDestructorVirtual`, unde destructorul derivatei nu rulează | 2.h |
| `Flota` ține `std::unique_ptr<Vehicul>`; copy assignment copiază fiecare vehicul cu `clone()`, păstrându-i tipul real | 2.i |
| Datele bazei sunt `private`; derivatele folosesc funcția `protected` `coeficientUzura()` | `make erori` |
| `override` cu semnătură greșită și moștenirea dintr-o clasă `final` nu compilează | `make erori` |
| `Vehicul` are `operator=` șters: `a = b` prin `Vehicul&` ar copia doar partea de bază (slicing) | `make erori` |

## 3. Spații de nume

```
transport                  Flota
 ├── unitati               Distanta, Oprire, Traseu
 │    └── literale         operator""_km, operator""_m
 ├── vehicule              Vehicul și derivatele, IIncarcabil, IElectric
 └── rapoarte              rapoarteGenerate
      ├── consola          afiseaza(const Flota&)
      └── csv              afiseaza(const Flota&)
demo                       funcțiile aplicației
exemple                    clasele scrise intenționat greșit
```

| Ce arată programul | Unde |
|---|---|
| Namespace-uri imbricate, cu sintaxa C++17 `namespace transport::vehicule { }` | toată biblioteca, 3.a |
| Cele trei feluri din laborator: numele complet (`transport::unitati::Distanta`), using-declarație (`using transport::vehicule::Camion;`), using-directivă (`using namespace transport::vehicule;`), plus alias (`namespace tv = transport::vehicule;`) | 3.b |
| Același nume în două namespace-uri: `consola::afiseaza` și `csv::afiseaza`; cu ambele using-directive, apelul e ambiguu | 3.c, `make erori` |
| Un namespace împărțit în trei fișiere (`Rapoarte.hpp`, `RaportConsola.cpp`, `RaportCsv.cpp`), cu o variabilă comună `rapoarteGenerate` | 3.d |
| Namespace-uri anonime: fiecare fișier de raport are propria funcție `separator()`, fără conflict la link-editare | 3.d |
| Căutarea după argument (ADL): `std::cout << distanta` găsește `operator<<` din `transport::unitati` fără `using` | 3.e |
| Literale `170_km + 2.5_km + 800_m`, disponibile doar după `using namespace transport::unitati::literale;` | 3.f, `make erori` |
| Namespace-ul global: `::firma` față de o variabilă locală cu același nume | 3.g |
| Un nume dintr-un namespace nu e vizibil fără calificare (GCC sugerează `did you mean 'transport::unitati::Distanta'?`) | `make erori` |

## Commit-urile

1. `Tema 4: structura, CMake si supraincarcarea operatorilor`
2. `Tema 4: mostenire, functii virtuale si pur virtuale, interfete`
3. `Tema 4: spatii de nume`

Fiecare commit se compilează și rulează singur.

Fiecare constructor, destructor și operator de atribuire afișează un mesaj.
