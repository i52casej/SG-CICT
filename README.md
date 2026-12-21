# SG-CICT

Sistema de Gestión del Centro de Instrumentación Científico-Técnica (CICT) de la Universidad de Córdoba.
Práctica final de Ingeniería del Software, curso 2026/27 · **Equipo 405**

## Equipo

* Juan Cátedra Seoane (i52casej)
* David Marín Lorenzo (i52malod)
* Jesús Moisés Caballero Moreno (i52camoj)

## Contenido

| Carpeta | Qué hay |
|---|---|
| `src` | Código fuente en C++ y datos de ejemplo |
| `tests` | Pruebas unitarias con Google Test |
| `video` | Enlace al vídeo tutorial |

## Vídeo tutorial

Enlace: https://drive.google.com/file/d/19cGb8-YjW6X1oj6z5CMs1NpE7B8Xsmn_/view?usp=sharing

## Compilar y ejecutar

Hace falta un compilador de C++17 y CMake. Desde la carpeta del proyecto:

```
cmake -S . -B build
cmake --build build
./build/sg-cict
```

En Windows con MinGW, añade `-G "MinGW Makefiles"` a la primera orden.

### Cuentas de ejemplo

La contraseña de todas es `demo1234`. Las contraseñas se guardan sin cifrar, así que no uses ninguna real.

| Correo | Perfil |
|---|---|
| `admin.demo@uco.es` | Administrador |
| `tecnico.demo@uco.es` | Técnico |
| `investigador.demo@uco.es` | Solicitante de la UCO |
| `externo@laboratorios.example` | Solicitante externo |
| `pendiente.demo@uco.es` | Cuenta pendiente de validar |

## Pruebas

```
cmake -S . -B build -DPRUEBAS=ON
cmake --build build
./build/pruebas
```
