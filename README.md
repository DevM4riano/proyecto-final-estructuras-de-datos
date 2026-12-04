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
