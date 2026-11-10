# Proiectul 1: biblioteca statică "transport"
cmake_minimum_required(VERSION 3.10)

project(transport VERSION 1.0 LANGUAGES CXX)

# Standardul C++ cerut (C++17: și pentru namespace a::b { } )
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(myfiles
    # 1. Supraîncărcarea operatorilor: namespace transport::unitati
    src/Distanta.cpp            inc/transport/Distanta.hpp
    src/Traseu.cpp              inc/transport/Traseu.hpp

    # 2. Moștenire, funcții virtuale și pur virtuale, interfețe: namespace transport::vehicule
                                inc/transport/IIncarcabil.hpp      # interfață
                                inc/transport/IElectric.hpp        # interfață
    src/Vehicul.cpp             inc/transport/Vehicul.hpp          # clasa de bază abstractă
    src/Autoturism.cpp          inc/transport/Autoturism.hpp
    src/AutoturismElectric.cpp  inc/transport/AutoturismElectric.hpp
    src/Camion.cpp              inc/transport/Camion.hpp
    src/Autobuz.cpp             inc/transport/Autobuz.hpp
    src/Flota.cpp               inc/transport/Flota.hpp            # namespace transport

    # 3. Spații de nume: transport::rapoarte e împărțit în trei fișiere (header + 2 surse)
                                inc/transport/Rapoarte.hpp
    src/RaportConsola.cpp                                          # transport::rapoarte::consola
    src/RaportCsv.cpp                                              # transport::rapoarte::csv
    src/Literale.cpp            inc/transport/Literale.hpp)        # transport::unitati::literale

# Biblioteca statică => libtransport.a
add_library(${PROJECT_NAME} STATIC ${myfiles})

# Directorul inc/ e exportat: cine leagă biblioteca poate scrie #include <transport/...>
target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
        $<INSTALL_INTERFACE:inc>)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)
endif()

# Exportul pentru "cmake --install": biblioteca în lib/, header-ele în inc/
install(TARGETS ${PROJECT_NAME} ARCHIVE DESTINATION lib)
install(DIRECTORY inc/ DESTINATION inc)
