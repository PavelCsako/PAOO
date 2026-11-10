# Proiectul 2: aplicația demonstrativă care folosește biblioteca statică "transport"
cmake_minimum_required(VERSION 3.10)

project(aplicatie LANGUAGES CXX)

# Standardul C++ cerut
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Dacă proiectul e compilat singur (nu din CMakeLists.txt-ul principal),
# aducem biblioteca din directorul vecin
if(NOT TARGET transport)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../transport ${CMAKE_CURRENT_BINARY_DIR}/transport)
endif()

set(myfiles
    src/main.cpp
    src/demonstratii.hpp

    # 1. Supraîncărcarea operatorilor
    src/operatori.cpp

    # 2. Moștenire, funcții virtuale și pur virtuale, interfețe
    src/exemple_mostenire.hpp
    src/mostenire.cpp

    # 3. Spații de nume
    src/spatii_de_nume.cpp)

add_executable(${PROJECT_NAME} ${myfiles})

# Legăm executabilul de biblioteca statică; calea spre transport/inc vine automat de la ea
target_link_libraries(${PROJECT_NAME} PRIVATE transport)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)
endif()

# Exemplul greșit de la cerința 2 (delete printr-un pointer la o bază fără destructor virtual) produce
# avertismentul -Wdelete-non-virtual-dtor. Implicit e oprit doar acolo; cu  cmake -DARATA_AVERTISMENTE=ON ..  se vede.
option(ARATA_AVERTISMENTE "Afișează avertismentele GCC pentru exemplele scrise intenționat greșit" OFF)
if(ARATA_AVERTISMENTE)
    target_compile_definitions(${PROJECT_NAME} PRIVATE ARATA_AVERTISMENTE)
endif()
