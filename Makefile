LIBS=-lraylib -lGL -lm -lpthread -ldl -lrt -lX11

CXXFLAGS=-std=c++23 -Wall -pedantic -Wformat -Werror

BIN=snaketwo

SRC=$(shell find src -name '*.cpp')
OBJ=$(addsuffix .o,$(basename $(SRC)))

release: CXXFLAGS += -O3 -march=native -mtune=native -flto -fomit-frame-pointer -funroll-loops -Wextra
release: exe

exe: $(OBJ)
	$(CXX) -o $(BIN) $^ $(CXXFLAGS) $(LIBS)

debug: CXXFLAGS += -O0 -g3 -ggdb3 -fno-omit-frame-pointer -fno-inline -Wall -Wextra -Wformat=2 -D_GLIBCXX_ASSERTIONS
debug: clean
debug: exe

run:
	$(MAKE) clean
	$(MAKE) exe
	./$(BIN) $(ARGS)

compile:
	$(MAKE) clean
	$(MAKE) exe

clean:
	find src -name '*.o' -delete
	find src -name '*.out' -delete
	rm -f ./$(BIN)

.PHONY: exe debug release clean compile
