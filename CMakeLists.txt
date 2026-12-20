cmake_minimum_required(VERSION 3.16)
project(SG-CICT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Clases del sistema (las usan el programa y las pruebas)
add_library(sgcict
    src/Administrador.cpp
    src/Almacen.cpp
    src/Equipo.cpp
    src/Incidencia.cpp
    src/Reserva.cpp
    src/Solicitante.cpp
    src/Tecnico.cpp
    src/Tipos.cpp
    src/Usuario.cpp)
target_include_directories(sgcict PUBLIC src)
target_compile_options(sgcict PRIVATE -Wall -Wextra)

add_executable(sg-cict src/main.cpp)
target_link_libraries(sg-cict PRIVATE sgcict)
target_compile_options(sg-cict PRIVATE -Wall -Wextra)
if(MINGW)
    target_link_options(sg-cict PRIVATE -static)
endif()

# Pruebas unitarias. Se activan con: cmake -S . -B build -DPRUEBAS=ON (descarga Google Test)
option(PRUEBAS "Compilar las pruebas unitarias" OFF)
if(PRUEBAS)
    include(FetchContent)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
        GIT_SHALLOW TRUE)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    enable_testing()
    add_executable(pruebas tests/test_hu02.cpp tests/test_hu05.cpp tests/test_hu07.cpp tests/test_hu11.cpp tests/test_rnf4.cpp)    
    target_link_libraries(pruebas PRIVATE sgcict GTest::gtest_main)
    if(MINGW)
        target_link_options(pruebas PRIVATE -static)
    endif()
    add_test(NAME pruebas COMMAND pruebas)
endif()
