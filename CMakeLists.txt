cmake_minimum_required(VERSION 3.24)
project(jeu_de_la_vie LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Logique du jeu (sans SFML) : partagée par le jeu et les tests
add_library(logique STATIC
    EtatCellule.h EtatCellule.cpp
    RegleEvolution.h RegleEvolution.cpp
    Cellule.h Cellule.cpp
    Grille.h Grille.cpp
    JeuDeLaVie.h JeuDeLaVie.cpp
    LecteurFichier.h LecteurFichier.cpp
    ExportateurFichier.h ExportateurFichier.cpp
    TestJeuDeLaVie.h TestJeuDeLaVie.cpp
)

# Tests unitaires : pas besoin de SFML
add_executable(tests_jeu_de_la_vie tests.cpp)
target_link_libraries(tests_jeu_de_la_vie PRIVATE logique)

# SFML 3 est téléchargé et compilé automatiquement la première fois
include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(jeu_de_la_vie
    main.cpp
    MenuDemarrage.h MenuDemarrage.cpp
    Application.h Application.cpp
    AffichageSFML.h AffichageSFML.cpp
)
target_link_libraries(jeu_de_la_vie PRIVATE logique SFML::Graphics)

# Exécutables autonomes : pas besoin des DLL de MinGW pour les lancer
if(MINGW)
    target_link_options(jeu_de_la_vie PRIVATE -static)
    target_link_options(tests_jeu_de_la_vie PRIVATE -static)
endif()
