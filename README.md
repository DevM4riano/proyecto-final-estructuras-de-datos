# Proyecto Final de Estructuras de Datos (Windows)

Proyecto final de la asignatura **Estructuras de Datos** del ITLA.

Es una demostración 3D en OpenGL donde las cajas de madera se guardan en una
**lista simplemente enlazada** implementada en `src/Lista.cpp`:

- `T` agrega una caja al final de la lista.
- Las teclas `1` a `9` eliminan la caja cuya posición coincida con el número.

Esta versión está preparada para compilarse y ejecutarse en **Windows** con
**MinGW-w64 de 32 bits**.

> **Importante:** el proyecto es de 32 bits. `glew32.dll` y `lib/libglfw3.a`
> incluidos son binarios i386 (32 bits) y **no** se pueden enlazar con un
> compilador de 64 bits (`x86_64-w64-mingw32-g++`). Use el toolchain i686.

## Requisitos

- Windows 10 u 11.
- MinGW-w64 **i686 (32 bits)** con `g++`, `make` y `dlltool`.
- Las dependencias ya vienen incluidas en el repositorio:
  - `includes/` — cabeceras de GLEW, GLFW, GLM y stb_image.
  - `lib/libglfw3.a` — GLFW estático para 32 bits.
  - `lib/glew32.def` — lista de exportaciones de GLEW (se usa para generar la
    librería de importación).
  - `glew32.dll` — DLL de GLEW para 32 bits (necesaria en tiempo de ejecución).

### Instalación recomendada con MSYS2

1. Instale [MSYS2](https://www.msys2.org/).
2. Abra la terminal **MSYS2 MinGW 32-bit** (importante: la de 32 bits, no la de
   UCRT64/64 bits).
3. Instale el compilador y `make`:

```sh
pacman -S --needed mingw-w64-i686-gcc make
```

## Compilación

Abra la terminal **MSYS2 MinGW 32-bit**, ubíquese en la carpeta raíz del
proyecto (donde está el `Makefile`) y ejecute:

```sh
make
```

Eso compila todos los fuentes y genera `main.exe` en la raíz del proyecto.

La primera vez, `make` genera `lib/libglew32.a` a partir de `lib/glew32.def`
usando `dlltool` (ya viene con MinGW). Si esa librería ya existe, no se vuelve a
generar.

Si su terminal no tiene `g++` de 32 bits en el `PATH`, indique el compilador
explícitamente:

```sh
make CXX=i686-w64-mingw32-g++
```

## Ejecución

`main.exe` **debe ejecutarse desde la carpeta raíz del proyecto**, porque los
modelos, texturas y shaders se cargan con rutas relativas
(`models/`, `textures/`, `shaders/`).

```sh
make run
```

o, desde la raíz del proyecto:

```sh
./main.exe
```

`glew32.dll` ya está en la raíz junto a `main.exe`, así que no hace falta copiar
nada más. La compilación enlaza estáticamente `libgcc` y `libstdc++`
(`-static-libgcc -static-libstdc++`), por lo que el ejecutable depende solo de
`glew32.dll` y de las DLL de sistema de Windows. No es necesario tener MSYS2
instalado para ejecutar el programa.

Si Windows reporta que falta `glew32.dll`, verifique que la DLL esté en la
misma carpeta que `main.exe`.

## Controles

| Tecla | Acción |
| --- | --- |
| Flechas o `W` `A` `S` `D` | Moverse por el mundo |
| `Z` / `X` | Subir / bajar (volar) |
| `T` | Agregar una caja de madera al final de la lista |
| `1` … `9` | Eliminar la caja en esa posición (índice basado en 0: `1` elimina la primera) |

## Estructura del proyecto

```
.
├── src/
│   ├── Lista.cpp        # Implementación de la lista simplemente enlazada
│   ├── Lista.h
│   ├── Elemento.cpp
│   ├── Elemento.h
│   └── main.cpp
├── motor_grafico/       # Motor de renderizado (OpenGL, cámara, mallas, shaders)
├── includes/            # Cabeceras de GLEW, GLFW, GLM y stb_image
├── lib/
│   ├── libglfw3.a       # GLFW estático (32 bits)
│   └── glew32.def       # Exportaciones de glew32.dll
├── models/              # Modelos .obj/.mtl/.md2
├── textures/            # Texturas
├── shaders/             # Shaders GLSL
├── glew32.dll           # GLEW (32 bits)
└── Makefile
```

## Limpieza

Para borrar los objetos, el ejecutable y la librería de importación generada:

```sh
make clean
```

## Notas

- El proyecto original se distribuía con una solución de Visual Studio que no
  forma parte de este repositorio. Aquí el flujo soportado es MinGW-w64 de
  32 bits mediante `Makefile`.
- Si desea usar Visual Studio, puede crear un proyecto vacío de C++ de **32
  bits** y enlazar GLEW/GLFW usted mismo; no es el camino recomendado.
