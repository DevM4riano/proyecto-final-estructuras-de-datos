# ============================================================
# Proyecto Final - Estructuras de Datos (Windows / MinGW-w64)
#
# Compilacion de 32 bits (i686): glew32.dll y lib/libglfw3.a son
# binarios i386. Use una terminal MinGW 32 bits o pase:
#   make CXX=i686-w64-mingw32-g++
# ============================================================

CXX       ?= g++
CXXFLAGS  ?= -std=c++17 -w
INCLUDES  := -I./includes
LDFLAGS   := -static-libgcc -static-libstdc++
LIBS      := -L./lib -lglew32 -lglfw3 -lopengl32 -lgdi32

# glew32.dll es de 32 bits: un compilador x86_64 no puede enlazarlo.
ifneq (,$(findstring x86_64,$(CXX)))
$(error "$(CXX)" es de 64 bits; use un compilador i686 (i686-w64-mingw32-g++))
endif

SRC := motor_grafico/Texture2D.cpp \
       motor_grafico/ShaderProgram.cpp \
       motor_grafico/MeshInterface.cpp \
       motor_grafico/Mesh.cpp \
       motor_grafico/Camera.cpp \
       src/Elemento.cpp \
       src/Lista.cpp \
       src/main.cpp

OBJ := Texture2D.o \
       ShaderProgram.o \
       MeshInterface.o \
       Mesh.o \
       Camera.o \
       Elemento.o \
       Lista.o \
       main.o

# Libreria de importacion de GLEW: se genera a partir de las
# exportaciones de glew32.dll listadas en lib/glew32.def.
GLEW_DEF := lib/glew32.def
GLEW_LIB := lib/libglew32.a

all: main.exe

main.exe: $(SRC) $(GLEW_LIB)
	$(CXX) -c $(SRC) $(INCLUDES) $(CXXFLAGS)
	$(CXX) $(OBJ) $(LDFLAGS) $(LIBS) -o main.exe

$(GLEW_LIB): $(GLEW_DEF)
	dlltool -d $(GLEW_DEF) -l $(GLEW_LIB)

run: main.exe
	./main.exe

clean:
	rm -f $(OBJ) main.exe $(GLEW_LIB)

.PHONY: all run clean
