SRC := $(wildcard src/*.cpp)
IMGUI := $(wildcard C:/include/ImGui/*.cpp)

all:
	g++ -static -Wall -I C:/include -L C:/lib64 -static-libstdc++ -static-libgcc -o main $(SRC) $(IMGUI) -lSDL3 -lSDL3_image -lSDL3_mixer -lmingw32