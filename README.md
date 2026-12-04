# Proyecto Final de Estructuras de Datos (Windows)

Proyecto final de la asignatura **Estructuras de Datos** del ITLA, asignado por
**Raydelto Hernandez** ([@raydelto](https://github.com/raydelto)).

Demo 3D en OpenGL donde cada caja de madera se guarda en una **lista
simplemente enlazada** implementada en `src/Lista.cpp`: la tecla `T` agrega una
caja al final y las teclas `1` a `9` eliminan la caja en esa posición.

*La solución recorre la lista una sola vez con dos punteros y reutiliza el
índice como contador; `agregar` queda O(1) manteniendo `_ultimo`. La versión de
Windows es autocontenida (GLEW y GLFW incluidos) para compilar con un solo
`make`, sin instalar dependencias.*

## Requisitos

- Windows 10 u 11 con MinGW-w64 de **32 bits** (`g++`, `make`, `dlltool`).
- Recomendado, con [MSYS2](https://www.msys2.org/): abrir la terminal **MSYS2
  MinGW 32-bit** e instalar el toolchain:

```sh
pacman -S --needed mingw-w64-i686-gcc make
```

`glew32.dll` y `lib/libglfw3.a` son binarios i386: no se pueden enlazar con un
compilador de 64 bits.

## Compilar

Desde la raíz del proyecto:

```sh
make
```

Eso genera `main.exe` y, la primera vez, `lib/libglew32.a` a partir de
`lib/glew32.def` usando `dlltool`.

Si su terminal no tiene `g++` de 32 bits en el `PATH`:

```sh
make CXX=i686-w64-mingw32-g++
```

## Ejecutar

Desde la raíz del proyecto, porque los modelos, texturas y shaders se cargan con
rutas relativas, y con `glew32.dll` junto a `main.exe`:

```sh
make run
```

## Controles

| Tecla | Acción |
| --- | --- |
| Flechas o `W` `A` `S` `D` | Moverse por el mundo |
| `Z` / `X` | Subir / bajar |
| `T` | Agregar una caja al final de la lista |
| `1` … `9` | Eliminar la caja en esa posición |

## Estructura

```
src/            solucion de la lista (Lista.cpp) y main
motor_grafico/  motor de renderizado (OpenGL, cámara, mallas, shaders)
includes/       GLEW, GLFW, GLM y stb_image
lib/            GLFW estático (32 bits) y exportaciones de GLEW
models/  textures/  shaders/   recursos
glew32.dll      GLEW (32 bits)
Makefile
```

## Limpieza

```sh
make clean
```
