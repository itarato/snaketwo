LIBS=-lraylib -lGL -lm -lpthread -ldl -lrt -lX11

CXXFLAGS=-std=c++23 -Wall -pedantic -Wformat -Werror

BIN=snaketwo

SRC=$(wildcard src/*.cpp)
OBJ=$(addsuffix .o,$(basename $(SRC)))

debug: CXXFLAGS += -O0 -DDEBUG -g
debug: exe

release: CXXFLAGS += -O3 -march=native -mtune=native -flto -fomit-frame-pointer -funroll-loops -Wextra
release: exe

exe: $(OBJ)
	$(CXX) -o $(BIN) $^ $(CXXFLAGS) $(LIBS)

run:
	$(MAKE) clean
	$(MAKE) exe
	./$(BIN)

compile:
	$(MAKE) clean
	$(MAKE) exe

clean:
	rm -f ./src/*.o
	rm -f ./src/*.out
	rm -f ./$(BIN)

.PHONY: exe debug release clean compile
