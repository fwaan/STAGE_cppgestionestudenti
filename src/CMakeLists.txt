cmake_minimum_required(VERSION 3.20)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(GestioneStudenti LANGUAGES CXX)

find_package(Threads REQUIRED)

add_executable(gestione_studenti
    main.cpp
    cpp/GestioneStudenti.cpp
    cpp/Studente.cpp
)

target_include_directories(gestione_studenti PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/hpp"
)

target_compile_features(gestione_studenti PRIVATE cxx_std_23)
target_link_libraries(gestione_studenti PRIVATE Threads::Threads)