# Tema 4 (lucrarea 7) – operatori, moștenire, spații de nume

Aplicație demonstrativă C++ pentru o firmă de transport, construită cu CMake, cu aceeași structură ca temele anterioare:

1. **transport**: bibliotecă statică (`libtransport.a`) cu header-ele în `inc/transport/` și sursele în `src/`
2. **aplicatie**: executabilul demonstrativ, care leagă biblioteca
3. **erori_compilare** (opțional): cod care **nu trebuie** să compileze, verificat cu `make erori`

| Cerință | Unde | Commit |
|---|---|---|
| 1. Supraîncărcarea operatorilor (obligatoriu copy + move assignment) | `transport::unitati::Distanta`, `transport::unitati::Traseu`, `aplicatie/src/operatori.cpp` | 1 |

## Structura

```
Tema4/
├── CMakeLists.txt                     # soluția: add_subdirectory(transport / aplicatie / erori_compilare)
├── transport/                         # proiectul 1: biblioteca statică
│   ├── CMakeLists.txt
│   ├── inc/transport/
│   │   ├── Distanta.hpp               # operatori membri (+ - * += == < ...) și friend (2 * d, <<)
│   │   └── Traseu.hpp                 # copy/move assignment, +=, +, [], ==, explicit operator bool, <<
│   └── src/  (implementările)
├── aplicatie/                         # proiectul 2: aplicația demonstrativă
│   ├── CMakeLists.txt
│   └── src/
│       ├── main.cpp
│       ├── demonstratii.hpp           # declarațiile din namespace-ul demo
│       └── operatori.cpp              # cerința 1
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
```

`valgrind --leak-check=full ./aplicatie/aplicatie` raportează `All heap blocks were freed` și `0 errors`.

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

Fiecare constructor, destructor și operator de atribuire al lui `Traseu` afișează un mesaj.
