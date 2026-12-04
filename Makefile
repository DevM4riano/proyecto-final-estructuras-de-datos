UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
	LIBS = -lGL -lGLEW -lglfw -ldl
	INCLUDES=-I ./includes
endif
ifeq ($(UNAME_S),Darwin)
FRAMEWORKS=-framework OpenGL

LIBS= -L/opt/homebrew/opt/glfw/lib \
	  -lglfw

INCLUDES=-I./includes \
		-I/opt/homebrew/opt/glfw/include \
		-I./include \
		-I/usr/local/include

SRC=third-party-source-code/glad.c
OBJ=bin/glad.o
endif

SRC += motor_grafico/Texture2D.cpp \
	motor_grafico/ShaderProgram.cpp \
	motor_grafico/MeshInterface.cpp \
	motor_grafico/Mesh.cpp \
	motor_grafico/Camera.cpp \
	src/Elemento.cpp \
	src/Lista.cpp \
	src/main.cpp

OBJ += bin/Texture2D.o \
	bin/ShaderProgram.o \
	bin/MeshInterface.o \
	bin/Mesh.o \
	bin/Camera.o \
	bin/Elemento.o \
	bin/Lista.o \
	bin/main.o

WARNINGS=-w

FLAGS=-std=c++11

all:
	g++ -c -g $(SRC) $(INCLUDES) $(WARNINGS) $(FLAGS)
	ls bin>/dev/null||mkdir bin
	mv *.o ./bin
	g++ -g $(OBJ) $(FRAMEWORKS) $(LIBS) $(INCLUDES) -o bin/main $(WARNINGS) $(FLAGS)
