CFLAGS = -Wall -g

SRC = $(wildcard src/**/*.c src/*.c *.c)
HEAD = $(wildcard src/**/*.h src/*.h *.h)
OBJ = $(patsubst %.c,%.o,$(SRC))

TARGET = sort

$(TARGET): $(OBJ) $(HEAD)
	cc ${CFLAGS} $^ -o $@

.PHONY: clean

clean:
	rm -rf $(TARGET) $(OBJ)
	rm -rf *core.[0-9]*

leak_test:
	valgrind --leak-check=full ./$(TARGET)
